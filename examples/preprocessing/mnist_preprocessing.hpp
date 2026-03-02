#pragma once

#include <string>
#include <filesystem>
#include <iostream>
#include <fstream>

uint32_t swap_uint32(uint32_t val) //Passer en Big Endian
{
    val = ((val << 8) & 0xFF00FF00) | ((val >> 8) & 0xFF00FF);
    return (val << 16) | (val >> 16);
}

void MNIST_preprocessing(const std::string& features_path, const std::string& labels_path)
{
    /*
    1. Créer un dossier preprocessed_mnist_datasets dans le répertoire /home/pierre/Documents/Programmation/deep-noticing/datasets et le clear si il existe déjà
    2. Copier les fichiers features_path et labels_path et les mettre dans le dossier /home/pierre/Documents/Programmation/deep-noticing/datasets/preprocessed_mnist_datasets
    3. Modifier l'en-tête des features : 
    En-tête actuel : Nombre magique | Nombre d'images | rowsize | colsize
    En-tête visé : Nombre magique | Nombre d'images (de sample) | Nombre de feature (de pixels) | Taille d'une feature en octet
    4. Modifier l'en-tête des labels :
    En-tête actuel : Nombre magique | Nombre d'images
    En-tête visé : Nombre magique | Nombre d'images | Taille d'un label
    */

    std::string output_directory = "/home/pierre/Documents/Programmation/deep-noticing/datasets/preprocessed_mnist_datasets";

    try {
        if (std::filesystem::exists(output_directory)) {
            std::filesystem::remove_all(output_directory); // Supprime tout le contenu et le dossier
        }
        std::filesystem::create_directories(output_directory); // Crée le dossier
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Erreur dossier : " << e.what() << std::endl;
        return;
    }

    std::filesystem::path preprocessed_features_path = std::filesystem::path(output_directory) / "features_preprocessed.bin";
    std::filesystem::path preprocessed_labels_path = std::filesystem::path(output_directory) / "labels_preprocessed.bin";

    std::filesystem::copy(features_path, preprocessed_features_path);
    //std::filesystem::copy(labels_path, preprocessed_labels_path); -->On crée un nouveau fichier donc pas besoin de le copier

    std::fstream features_files(preprocessed_features_path, std::ios::binary | std::ios::in | std::ios::out);
    if(features_files)
    {
        uint32_t magic, count, rows, cols;
        features_files.read(reinterpret_cast<char*>(&magic), 4);
        features_files.read(reinterpret_cast<char*>(&count), 4);
        features_files.read(reinterpret_cast<char*>(&rows), 4);
        features_files.read(reinterpret_cast<char*>(&cols), 4);

        uint32_t num_features = 784; // 28 * 28 (Big Endian si nécessaire)
        uint32_t feature_size = 1;   // 1 octet par pixel

        uint32_t num_feature_BE = swap_uint32(num_features);
        uint32_t features_size_BE = swap_uint32(feature_size);

        features_files.seekp(8); 
        features_files.write(reinterpret_cast<char*>(&num_feature_BE), 4);
        features_files.write(reinterpret_cast<char*>(&features_size_BE), 4);
        features_files.close();

        std::cout << "[MNIST PREPROCESSING] Fichier de features préprocessé avec succès dans " << output_directory << std::endl;
    }

    //Modification du fichier de labels : on doit créer un nouveau fichier
    std::ifstream src(labels_path, std::ios::binary);
    std::ofstream dst(preprocessed_labels_path, std::ios::binary);

    if (src && dst) 
    {
        uint32_t magic, count;
        src.read(reinterpret_cast<char*>(&magic), 4);
        src.read(reinterpret_cast<char*>(&count), 4);

        uint32_t label_size_BE = swap_uint32(1);

        dst.write(reinterpret_cast<char*>(&magic), 4);
        dst.write(reinterpret_cast<char*>(&count), 4);
        dst.write(reinterpret_cast<char*>(&label_size_BE), 4);

        uint32_t real_count = swap_uint32(count); // On repasse en Little Endian pour la boucle
        
        std::vector<char> buffer(real_count);
        src.read(buffer.data(), real_count);
        dst.write(buffer.data(), real_count);

        dst.close();
        src.close();

        std::cout << "[MNIST PREPROCESSING] Fichier de labels préprocessé avec succès dans " << output_directory << std::endl;
    }
}