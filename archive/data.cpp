/*#include <data.hpp>

Data::Data()
{
    m_features_vector = new std::vector<uint8_t>;
}

Data::~Data()
{
    delete m_features_vector;
}

//void set_features_vector(std::vector<uint8_t>*);
void Data::set_features_vector(std::vector<uint8_t>* vector)
{
    m_features_vector = vector;
}

//void Data::append_to_features_vector(uint8_t value)
void Data::append_to_features_vector(uint8_t value)
{
    m_features_vector->push_back(value);
}

//void Data::set_label(uint8_t value)
void Data::set_label(uint8_t value)
{
    m_label = value;
}

void Data::set_enumerated_label(int value)
{
    m_enum_label = value;
}

int Data::get_features_vector_size()
{
    return m_features_vector->size();
}

//uint8_t get_label();
uint8_t Data::get_label()
{
    return m_label;
}

int Data::get_enumerated_label()
{
    return m_enum_label;
}

//std::vector<uint8_t>* get_features_vector();
std::vector<uint8_t>* Data::get_features_vector()
{
    return m_features_vector;


private:

std::vector<F>* m_features_vector; //std::vector<uint8_t>* m_features_vector;
L m_label; //uint8_t m_label;
int m_enum_label;

    */