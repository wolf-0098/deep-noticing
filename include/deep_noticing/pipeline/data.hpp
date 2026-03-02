#pragma once

#include <vector>
#include <stdint.h>

template <typename F,typename L>
class Data
{
    public:

    Data()
    {
        m_features_vector = new std::vector<F>; //m_features_vector = new std::vector<uint8_t>;
    }

    ~Data()
    {
        delete m_features_vector;
    }

    //SETTERS
    void set_features_vector(std::vector<F>* vector)
    {
        m_features_vector = vector;
    }

    void append_to_features_vector(const F &value)
    {
        m_features_vector->push_back(value);
    }

    void set_label(const L &value)
    {
        m_label = value;
    }

    void set_enumerated_label(int &value)
    {
        m_enum_label = value;
    }

    //GETTERS
    std::vector<F>* get_features_vector()
    {
        return m_features_vector;
    }

    int get_features_vector_size()
    {
        return m_features_vector->size();
    }

    L get_label()
    {
        return m_label;
    }

    int get_enumerated_label()
    {
        return m_enum_label;
    }


    private:

    std::vector<F>* m_features_vector;
    L m_label;
    int m_enum_label;
};