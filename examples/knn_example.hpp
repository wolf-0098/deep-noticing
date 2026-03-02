#include <deep_noticing/deep_noticing.hpp>
#include "../examples/preprocessing/mnist_preprocessing.hpp"

//Avant preprocessing
#define PATH_FEATURES "/home/pierre/Documents/Programmation/deep-noticing/datasets/train-images-idx3-ubyte"
#define PATH_LABELS "/home/pierre/Documents/Programmation/deep-noticing/datasets/train-labels-idx1-ubyte"
//Après preprocessing
#define PATH_PREPROCESSED_FEATURES "/home/pierre/Documents/Programmation/deep-noticing/datasets/preprocessed_mnist_datasets/features_preprocessed.bin"
#define PATH_PREPROCESSED_LABELS "/home/pierre/Documents/Programmation/deep-noticing/datasets/preprocessed_mnist_datasets/labels_preprocessed.bin"
//Indice de la fonction de méthode de calcul des distances
#define METHODE_CALCUL_DISTANCE 'e'

//Exemple d'implémentation de l'algorithme K-nearest neigbors

#define MINST_FEATURE_TYPE uint8_t
#define MINST_LABEL_TYPE uint8_t

void KNN_algorithm_implementation() //MNIST
{
    Handler<MINST_FEATURE_TYPE, MINST_LABEL_TYPE>* data_handler = new Handler<MINST_FEATURE_TYPE, MINST_LABEL_TYPE>();

    MNIST_preprocessing(PATH_FEATURES, PATH_LABELS); //Preprocessing files

    data_handler->read_features_vector(PATH_PREPROCESSED_FEATURES);
    data_handler->read_features_labels(PATH_PREPROCESSED_LABELS);

    data_handler->count_classes();
    data_handler->split_data();

    KNN<MINST_FEATURE_TYPE, MINST_LABEL_TYPE>* KNN_manager = new KNN<MINST_FEATURE_TYPE, MINST_LABEL_TYPE>(10, data_handler);
    KNN_manager->set_method_index(METHODE_CALCUL_DISTANCE);

    double performance = 0;
    double best_performance = 0;

    KNN_manager->set_k(1);
    int best_k = 1;

    performance = KNN_manager->validate_performance();
    best_performance = performance;
    for(int i = 2; i < 5; i++)
    {
        KNN_manager->set_k(i);
        performance = KNN_manager->validate_performance();
        if(performance > best_performance)
        {
            best_performance = performance;
            best_k = i;
        }
    }

    KNN_manager->set_k(best_k);
    KNN_manager->test_performance();

    delete KNN_manager;
    delete data_handler;
}