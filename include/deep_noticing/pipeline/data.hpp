#pragma once

#include <vector>
#include <stdint.h>

template <typename F,typename L>
class Data
{
    public:

    Data();
    ~Data();

    //SETTERS
    void set_features_vector(std::vector<F>* vector);
    void append_to_features_vector(const F &value);
    void set_label(const L &value);
    void set_enumerated_label(int &value);
    void set_class_vector(int count);

    //GETTERS
    std::vector<F>* get_features_vector();
    int get_features_vector_size();
    L get_label();
    int get_enumerated_label();

    private:

    std::vector<F>* m_features_vector;
    L m_label;
    int m_enum_label;

    std::vector<int>* m_class_vector;
};



template <typename F,typename L>
Data<F, L>::Data()
{
    m_features_vector = new std::vector<F>; //m_features_vector = new std::vector<uint8_t>;
}



template <typename F,typename L>
Data<F, L>::~Data()
{
    delete m_features_vector;
    delete m_class_vector;
}



template <typename F,typename L>
void Data<F, L>::set_features_vector(std::vector<F>* vector)
{
    m_features_vector = vector;
}



template <typename F,typename L>
void Data<F, L>::append_to_features_vector(const F &value)
{
    m_features_vector->push_back(value);
}



template <typename F,typename L>
void Data<F, L>::set_label(const L &value)
{
    m_label = value;
}



template <typename F,typename L>
void Data<F, L>::set_enumerated_label(int &value)
{
    m_enum_label = value;
}



template <typename F,typename L>
void Data<F, L>::set_class_vector(int count)
{
    /*m_class_vector = new std::vector<int>; //double ?
    for(int i = 0; i < count; i++)
    {
        if(i == m_label) { m_class_vector[i] = 1; }
        else { m_class_vector[i] = 0; }
    }*/
}



template <typename F,typename L>
std::vector<F>* Data<F, L>::get_features_vector()
{
    return m_features_vector;
}



template <typename F,typename L>
int Data<F, L>::get_features_vector_size()
{
    return m_features_vector->size();
}



template <typename F,typename L>
L Data<F, L>::get_label()
{
    return m_label;
}



template <typename F,typename L>
int Data<F, L>::get_enumerated_label()
{
    return m_enum_label;
}