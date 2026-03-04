#pragma once

#include <deep_noticing/pipeline/data.hpp>
#include <deep_noticing/pipeline/handler.hpp>

#include <vector>
#include <algorithm>

template <typename F,typename L>
class KNN
{
    public:

    KNN(int value, Handler<F, L>* addr_Handler);

    ~KNN();

    void find_k_nearest(Data<F, L>* query_point, char method_index);

    int predict(); //Retourne n'enumerated_label

    double calculate_distance_euclid(Data<F, L>* query_point, Data<F, L>* input);

    double calculate_distance_manhattan(Data<F, L>* query_point, Data<F, L>* input);

    double validate_performance();

    double test_performance();

    //SETTERS
    void set_k(int value);
    
    void set_method_index(char value);


    private:

    typedef double (KNN::*DISTANCE_METHOD)(Data<F, L>*, Data<F, L>*);

    int m_k;
    char m_method_index;
    std::vector<Data<F, L>*>* m_neighbors;
    Handler<F, L>* m_handler;;
};



template <typename F,typename L>
KNN<F, L>::KNN(int value, Handler<F, L>* addr_Handler): m_k(value), m_handler(addr_Handler), m_neighbors(nullptr) {}



template <typename F,typename L>
KNN<F, L>::~KNN()
{
    delete m_neighbors;
}



template <typename F,typename L>
void KNN<F, L>::find_k_nearest(Data<F, L>* query_point, char method_index)
{
    if(m_neighbors == nullptr) { m_neighbors = new std::vector<Data<F, L>*>; }
    else { m_neighbors->clear(); }

    DISTANCE_METHOD distance_function = nullptr;

    if(method_index == 'e') { distance_function = &KNN::calculate_distance_euclid; }
    else if(method_index == 'm') { distance_function = &KNN::calculate_distance_manhattan; }
    else
    {
        std::cerr << "[KNN ALGORITHM] Erreur d'argument dans la sélection de la méthode de calcul des distances" << std::endl;
        exit(1);
    }

    std::vector<Data<F, L>*>* training_data = m_handler->get_training_data(); //Récupération de l'adresse de la training data

    std::vector<std::pair<double, Data<F, L>*>> tableau_des_distances;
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



template <typename F,typename L>
int KNN<F, L>::predict() //Retourne n'enumerated_label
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



template <typename F,typename L>
double KNN<F, L>::calculate_distance_euclid(Data<F, L>* query_point, Data<F, L>* input)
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



template <typename F,typename L>
double KNN<F, L>::calculate_distance_manhattan(Data<F, L>* query_point, Data<F, L>* input)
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



template <typename F,typename L>
double KNN<F, L>::validate_performance()
{
    int count = 0;
    int data_index = 0;

    std::vector<Data<F, L>*>* validation_data = m_handler->get_validation_data();

    for(Data<F, L>* query_point : *validation_data)
    {
        find_k_nearest(query_point, m_method_index);
        int prediction = predict(); //L'enumerated label

        if(prediction == query_point->get_enumerated_label()) { count++; }
        data_index++;

        /*std::cout << "Prédiction : " << static_cast<int>(m_handler->get_label_from_enum(prediction)) 
                << " | Chiffre réel : " << static_cast<int>(query_point->get_label()) << "\n";
        std::cout << "[KNN ALGORITHM] Performance actuelle : " << ((double)count*100) / ((double)data_index) << "% \n";*/
    }
    double current_performance = ((double)count*100) / ((double)validation_data->size());
    std::cout << "[KNN ALGORITHM] Performance de validation : " << current_performance << "'%' avec k = " << m_k << std::endl;
    return current_performance;
}



template <typename F,typename L>
double KNN<F, L>::test_performance()
{
    int count = 0;
    std::vector<Data<F, L>*>* test_data = m_handler->get_test_data();

    for(Data<F, L>* query_point : *test_data)
    {
        find_k_nearest(query_point, m_method_index);
        int prediction = predict(); //L'enumerated_label
        
        if(prediction == query_point->get_enumerated_label()) { count++; }
    }
    double current_performance = ((double)count*100) / ((double)test_data->size());
    std::cout << "[KNN ALGORITHM] Performance de test : " << current_performance << "%" << std::endl;
    return current_performance;
}



template <typename F,typename L>
void KNN<F, L>::set_k(int value)
{
    m_k = value;
}



template <typename F,typename L>
void KNN<F, L>::set_method_index(char value)
{
    m_method_index = value;
}