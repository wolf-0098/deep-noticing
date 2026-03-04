#pragma once

#include <deep_noticing/pipeline/data.hpp>
#include <deep_noticing/utils/utils.hpp>

#include <stdint.h>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <unordered_set>
#include <iostream>



template <typename F,typename L>
class Handler
{
    public:

    Handler();
    ~Handler();
    
    std::pair<std::string, std::string> read_csv(const std::string path);
    void read_features_vector(const std::string& path);
    void read_features_labels(const std::string& path);
    void count_classes();
    void split_data();
    F conversion_features_from_uint8_t_to_F(std::vector<uint8_t>& bytes);
    L conversion_labels_from_uint8_t_to_L(std::vector<uint8_t>& bytes);

    //GETTERS
    std::vector<Data<F, L>*>* get_training_data();
    std::vector<Data<F, L>*>* get_test_data();
    std::vector<Data<F, L>*>* get_validation_data();
    L get_label_from_enum(int enum_label);

    private:

    std::vector<Data<F, L>*>* m_data_array;
    std::vector<Data<F, L>*>* m_training_data;
    std::vector<Data<F, L>*>* m_test_data;
    std::vector<Data<F, L>*>* m_validation_data;

    int m_num_classes;
    int m_features_vector_size;
    std::map<L, int> m_class_map; //std::map<uint8_t, int> m_class_map;
    std::vector<L> m_enum_to_label; //std::vector<uint8_t> m_enum_to_label;

    const double m_TRAIN_SET_PERCENT = 0.75;
    const double m_TEST_SET_PERCENT = 0.20;
    const double m_VALIDATION_PERCENT = 0.05;
};



template <typename F,typename L>
Handler<F, L>::Handler()
{
    m_data_array = new std::vector<Data<F, L>*>;
    m_training_data = new std::vector<Data<F, L>*>;
    m_test_data = new std::vector<Data<F, L>*>;
    m_validation_data = new std::vector<Data<F, L>*>;
}



template <typename F,typename L>
Handler<F, L>::~Handler()
{
    //Supprimer dynamiquement les variables
    for (auto d : *m_data_array)
    {
        delete d;
    }
    delete m_data_array;
    delete m_training_data;
    delete m_test_data;
    delete m_validation_data;
}



template <typename F,typename L>
std::pair<std::string, std::string> Handler<F, L>::read_csv(const std::string path)
{
    return (std::pair<std::string, std::string>){"1", "2"};
}



template <typename F,typename L>
void Handler<F, L>::read_features_vector(const std::string& path)
{
    uint32_t header[4]; // Nombre magique | Nombre d'images (de sample) | Nombre de feature (de pixels) | Taille d'une feature en octet
    unsigned char bytes[4];
    FILE *f = fopen(path.c_str(), "rb");
    if (f)
    {
        for (int i = 0; i < 4; i++) //Lecture du header
        {
            if(fread(bytes, sizeof(uint32_t), 1, f)) //le deuxième argument vaut 4 bytes car c'est la taille de chacun des nombres du header
            {
                header[i] = convert_to_little_endian(bytes);
            }
        }
        std::cout << "[FILE HANDLER] Input File Header obtenu avec succès" << std::endl;

        for(int i = 0; i < header[1]; i++) //Pour chacune des images
        {
            Data<F, L>* d = new Data<F, L>();                
            std::vector<uint8_t> element(header[3]); //On crée un vecteur de uint8_t où chaque ligne est un byte d'une feature
            for(int j = 0; j < header[2]; j++) //Pour chaque feature dans une image
            {
                if(fread(element.data(), header[3], 1, f)) //if(fread(feature_bytes.data(), header[3], 1, f))
                {
                    //La conversion se fait ici : on passe un uint8_t à une fonction qui attend un F
                    //Il faut donc convertir le uint8_t en F
                    //On passe donc à une fonction spécifique définie en dehors de la librairie ce vecteur de uint8_t qui va rendre une feature de type F

                    F converted_element = conversion_features_from_uint8_t_to_F(element);

                    d->append_to_features_vector(converted_element);
                } else
                { 
                    std::cerr << "[FILE HANDLER] Problème dans la lecture des données du fichier [Features]" << std::endl;
                    exit(1);
                }
            }
            m_data_array->push_back(d);
        }
        fclose(f);
        std::cout << "[FILE HANDLER] Un nombre de " << m_data_array->size() << " feature vectors ont été lues et stockées avec succès" << std::endl;
    } else
    { 
        std::cerr << "[FILE HANDLER] Erreur dans l'ouverture du fichier [Features]" << std::endl;
        exit(1);
    }
}



template <typename F,typename L>
void Handler<F, L>::read_features_labels(const std::string& path)
{
    uint32_t header[3]; // Nombre magique | Nombre d'images (de samples) | Taille d'un label en octets
    unsigned char bytes[4];
    FILE *f = fopen(path.c_str(), "rb");
    if (f)
    {
        for (int i = 0; i < 3; i++)
        {
            if(fread(bytes, 4, 1, f))//if(fread(bytes, sizeof(bytes), 1, f))
            {
                header[i] = convert_to_little_endian(bytes);
            }
        }
        std::cout << "[FILE HANDLER] Label File Header obtenu avec succès" << std::endl;

        /*std::cout << "[DEBUG] Magic: " << header[0] 
                << " | Count: " << header[1] 
                << " | Size: " << header[2] << std::endl;*/

        std::vector<uint8_t> element(header[2]); //On crée un vecteur de uint8_t où chaque ligne est un byte d'un label
        for(int i = 0; i < header[1]; i++) //Pour chacun des labels
        {
            if(fread(element.data(), header[2], 1, f))
            {
                L converted_element = conversion_labels_from_uint8_t_to_L(element);

                //if (i < 10) std::cout << "DEBUG: Label index " << i << " lu: " << (int)converted_element << std::endl;

                m_data_array->at(i)->set_label(converted_element);
            } else 
            { 
                /*std::cout << "[FILE HANDLER] Problème dans la lecture des labels " << std::endl;
                exit(1);*/
                std::cerr << "[FILE HANDLER] Erreur fatale à l'index " << i << std::endl;
                fclose(f);
                exit(1);
            }
        }
        std::cout << "[FILE HANDLER] Un nombre de " << m_data_array->size() << " labels ont été lus et stockés avec succès" << std::endl;
        fclose(f);
    } else
    { 
        std::cerr << "[FILE HANDLER] Erreur dans l'ouverture du fichier [Labels]" << std::endl;
        exit(1);
    }
}



template <typename F,typename L>
void Handler<F, L>::count_classes()
{
    int count = 0;
    for(unsigned i = 0; i < m_data_array->size(); i++)
    {
        L label_brut = m_data_array->at(i)->get_label();
        if(m_class_map.find(label_brut) == m_class_map.end())
        {
            m_class_map[label_brut] = count;
            count++;
            m_enum_to_label.push_back(label_brut);
        }
        m_data_array->at(i)->set_enumerated_label(m_class_map[label_brut]);
    }
    m_num_classes = count;
    std::cout << "[FILE HANDLER] " << m_num_classes << " classes ont été extraites avec succès" << std::endl;
}



template <typename F,typename L>
void Handler<F, L>::split_data()
{
    std::unordered_set<int> used_indexes;
    int train_size = m_data_array->size() * m_TRAIN_SET_PERCENT;
    int test_size = m_data_array->size() * m_TEST_SET_PERCENT;
    int validation_size = m_data_array->size() * m_VALIDATION_PERCENT;

    //TRAINING DATA

    int count = 0;
    while(count < train_size)
    {
        int random_index = rand() % m_data_array->size(); //Nombre entre 0 et m_data_array->size() - 1
        if(used_indexes.find(random_index) == used_indexes.end())
        {
            m_training_data->push_back(m_data_array->at(random_index));
            used_indexes.insert(random_index);
            count++;
        }
    }

    //TEST DATA

    count = 0;
    while(count < test_size)
    {
        int random_index = rand() % m_data_array->size(); //Nombre entre 0 et m_data_array->size() - 1
        if(used_indexes.find(random_index) == used_indexes.end())
        {
            m_test_data->push_back(m_data_array->at(random_index));
            used_indexes.insert(random_index);
            count++;
        }
    }

    //VALIDATION DATA

    count = 0;
    while(count < validation_size)
    {
        int random_index = rand() % m_data_array->size(); //Nombre entre 0 et m_data_array->size() - 1
        if(used_indexes.find(random_index) == used_indexes.end())
        {
            m_validation_data->push_back(m_data_array->at(random_index));
            used_indexes.insert(random_index);
            count++;
        }
    }

    std::cout << "[FILE HANDLER] Split data function : Training data size : " << m_training_data->size() << "\n"
    << "[FILE HANDLER] Split data function : Test data size : " << m_test_data->size() << "\n"
    << "[FILE HANDLER] Split data function : Validation data size : " << m_validation_data->size() << std::endl;
}



template <typename F,typename L>
F Handler<F, L>::conversion_features_from_uint8_t_to_F(std::vector<uint8_t>& bytes)
{
    return static_cast<F>(bytes[0]);
}



template <typename F,typename L>
L Handler<F, L>::conversion_labels_from_uint8_t_to_L(std::vector<uint8_t>& bytes)
{
    return static_cast<L>(bytes[0]);
}



template <typename F,typename L>
std::vector<Data<F, L>*>* Handler<F, L>::get_training_data()
{
    return m_training_data;
}



template <typename F,typename L>
std::vector<Data<F, L>*>* Handler<F, L>::get_test_data()
{
    return m_test_data;
}



template <typename F,typename L>
std::vector<Data<F, L>*>* Handler<F, L>::get_validation_data()
{
    return m_validation_data;
}



template <typename F,typename L>
L Handler<F, L>::get_label_from_enum(int enum_label)
{
    return m_enum_to_label[enum_label];
}