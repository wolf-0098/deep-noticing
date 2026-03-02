/*#include <knn.hpp>
#include <handler.hpp>
#include <data.hpp>

#include <iostream>
#include <cmath>
#include <stdint.h>
#include <algorithm>
#include <map>

KNN::KNN(int value, Handler* addr_Handler): m_k(value), m_handler(addr_Handler), m_neighbors(nullptr) {}

KNN::~KNN()
{
    delete m_neighbors;
}

void KNN::find_k_nearest(Data* query_point, char method_index)
{
    if(m_neighbors == nullptr) m_neighbors = new std::vector<Data*>;
    else m_neighbors->clear();

    DISTANCE_METHOD distance_function = nullptr;

    if(method_index == 'e') { distance_function = &KNN::calculate_distance_euclid; }
    else if(method_index == 'm') { distance_function = &KNN::calculate_distance_manhattan; }
    else
    {
        std::cerr << "[KNN ALGORITHM] Erreur d'argument dans la sélection de la méthode de calcul des distances" << std::endl;
        exit(1);
    }

    std::vector<Data*>* training_data = m_handler->get_traning_data(); //Récupération de l'adresse de la training data

    std::vector<std::pair<double, Data*>> tableau_des_distances;
    for(int i = 0; i < training_data->size(); i++)
    {
        double distance = (this->*distance_function)(query_point, training_data->at(i));
        tableau_des_distances.push_back({distance, training_data->at(i)});
    }
    //std::sort(tableau_des_distances.begin(), tableau_des_distances.end());
    std::partial_sort(tableau_des_distances.begin(), 
                      tableau_des_distances.begin() + m_k, 
                      tableau_des_distances.end());

    for(int i = 0; i < m_k; i++)
    {
        m_neighbors->push_back(tableau_des_distances[i].second);
    }
}

void KNN::set_k(int value)
{
    m_k = value;
}

void KNN::set_method_index(char value)
{
    m_method_index = value;
}

int KNN::predict() //Retourne n'enumerated_label
{
    std::map<int, int> class_frequencies;

    for(int i = 0; i < m_neighbors->size(); i++)
    {
        if(class_frequencies.find(m_neighbors->at(i)->get_enumerated_label()) == class_frequencies.end())
        {
            class_frequencies[m_neighbors->at(i)->get_enumerated_label()] = 1;
        } else
        {
            class_frequencies[m_neighbors->at(i)->get_enumerated_label()]++;
        }
        //class_frequencies[m_neighbors->at(i)->get_label()]++;
    }

    int best_enumerated_class = 0;
    int max_frequency = 0;

    for(auto kv : class_frequencies)
    {
        if(kv.second > max_frequency)
        {
            max_frequency = kv.second;
            best_enumerated_class = kv.first;
        }
    }
    return best_enumerated_class;
}

double KNN::calculate_distance_euclid(Data* query_point, Data* input)
{
    double distance = 0.0;

    if(query_point->get_features_vector_size() != input->get_features_vector_size())
    {
        std::cerr << "[KNN ALGORITHM] Erreur dans le calcul de distance euclidienne : différence de taille entre les features du query_point et de l'input" << std::endl;
        exit(1);
    }

    for(unsigned i = 0; i < query_point->get_features_vector_size(); i++)
    {
        double diff = static_cast<double>(query_point->get_features_vector()->at(i)) - static_cast<double>(input->get_features_vector()->at(i));
        distance = distance + diff * diff;
    }
    //distance = sqrt(distance); //Pas obligatoire apparement
    return distance;
}

double KNN::calculate_distance_manhattan(Data* query_point, Data* input)
{
    double distance = 0.0;

    if(query_point->get_features_vector_size() != input->get_features_vector_size())
    {
        std::cerr << "[KNN ALGORITHM] Erreur dans le calcul de distance manhattan : différence de taille entre les features du query_point et de l'input" << std::endl;
        exit(1);
    }

    for(unsigned i = 0; i < query_point->get_features_vector_size(); i++)
    {
        distance += std::abs(static_cast<double>(query_point->get_features_vector()->at(i)) - static_cast<double>(input->get_features_vector()->at(i)));
    }
    return distance;
}

double KNN::validate_performance()
{
    int count = 0;
    int data_index = 0;

    std::vector<Data*>* validation_data = m_handler->get_validation_data();

    for(Data* query_point : *validation_data)
    {
        find_k_nearest(query_point, m_method_index);
        int prediction = predict(); //L'enumerated label

        if(prediction == query_point->get_enumerated_label()) { count++; }
        data_index++;

        /*std::cout << "Prédiction : " << static_cast<int>(m_handler->get_label_from_enum(prediction)) 
                << " | Chiffre réel : " << static_cast<int>(query_point->get_label()) << "\n";
        std::cout << "[KNN ALGORITHM] Performance actuelle : " << ((double)count*100) / ((double)data_index) << "% \n";
    }
    double current_performance = ((double)count*100) / ((double)validation_data->size());
    std::cout << "[KNN ALGORITHM] Performance de validation : " << current_performance << "'%' avec k = " << m_k << std::endl;
    return current_performance;
}

double KNN::test_performance()
{
    int count = 0;
    std::vector<Data*>* test_data = m_handler->get_test_data();

    for(Data* query_point : *test_data)
    {
        find_k_nearest(query_point, m_method_index);
        int prediction = predict(); //L'enumerated_label
        
        if(prediction == query_point->get_enumerated_label()) { count++; }
    }
    double current_performance = ((double)count*100) / ((double)test_data->size());
    std::cout << "[KNN ALGORITHM] Performance de test : " << current_performance << "%" << std::endl;
    return current_performance;
}




void KNN::find_k_nearest(Data* query_point)
{
    m_neighbors = new std::vector<Data*>;
    double min = std::numeric_limits<double>::max();
    double previous_min = min;
    int index = 0;
    std::vector<Data*>* training_data = m_handler->get_traning_data(); //Récupération de l'adresse de la training data
    for(int i = 0; i < m_k; i++)
    {
        if(i == 0)
        {
            for(int j = 0; j < training_data->size(); j++)
            {
                double distance = calculate_distance_euclid(query_point, training_data->at(j));
                training_data->at(j)->set_knn_distance(distance);
                if(distance < min)
                {
                    min = distance;
                    index = j;
                }
            }
            m_neighbors->push_back(training_data->at(index));
            previous_min = min;
            min = std::numeric_limits<double>::max();
        } else
        {
            for(int j = 0; j < training_data->size(); j++)
            {
                double distance = calculate_distance_euclid(query_point, training_data->at(j));
                if(distance > previous_min && distance < min)
                {
                    min = distance;
                    index = j;

                }
            }
            m_neighbors->push_back(training_data->at(index));
            previous_min = min;
            min = std::numeric_limits<double>::max();
        }
    }
}
*/