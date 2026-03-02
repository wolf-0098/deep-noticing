/*#include <handler.hpp>
#include <data.hpp>

#include <iostream>

Handler::Handler()
{
    m_data_array = new std::vector<Data*>;
    m_training_data = new std::vector<Data*>;
    m_test_data = new std::vector<Data*>;
    m_validation_data = new std::vector<Data*>;
}

Handler::~Handler()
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

void Handler::read_features_vector(std::string path)
{
    uint32_t header[4]; // Nombre magique | Nombre d'images | rowsize | colsize
    unsigned char bytes[4];
    FILE *f = fopen(path.c_str(), "r");
    if (f)
    {
        for (int i = 0; i < 4; i++)
        {
            if(fread(bytes, sizeof(bytes), 1, f))
            {
                header[i] = convert_to_little_endian(bytes);
            }
        }
        std::cout << "[FILE HANDLER] Input File Header obtenu avec succès" << std::endl;
        int image_size = header[2]*header[3];
        for(int i = 0; i < header[1]; i++)
        {
            Data* d = new Data();
            uint8_t element[1];
            for(int j = 0; j < image_size; j++)
            {
                if(fread(element, sizeof(element), 1, f))
                {
                    d->append_to_features_vector(element[0]);
                } else
                { 
                    std::cerr << "[FILE HANDLER] Problème dans la lecture des données du fichier [Features]" << std::endl;
                    exit(1);
                }
            }
            m_data_array->push_back(d);
        }
        std::cout << "[FILE HANDLER] Un nombre de " << m_data_array->size() << " feature vectors ont été lues et stockées avec succès" << std::endl;
    } else
    { 
        std::cerr << "[FILE HANDLER] Erreur dans l'ouverture du fichier [Features]" << std::endl;
        exit(1);
    }
}

void Handler::read_features_labels(std::string path)
{
    uint32_t header[2]; // Nombre magique | Nombre d'images
    unsigned char bytes[4];
    FILE *f = fopen(path.c_str(), "r");
    if (f)
    {
        for (int i = 0; i < 2; i++)
        {
            if(fread(bytes, sizeof(bytes), 1, f))
            {
                header[i] = convert_to_little_endian(bytes);
            }
        }
        std::cout << "[FILE HANDLER] Label File Header obtenu avec succès" << std::endl;
        for(int i = 0; i < header[1]; i++)
        {
            uint8_t element[1];
            if(fread(element, sizeof(element), 1, f))
            {
                m_data_array->at(i)->set_label(element[0]);
            } else
            { 
                std::cerr << "[FILE HANDLER] Problème dans la lecture des données du fichier [Labels]" << std::endl;
                exit(1);
            }
        }
        std::cout << "[FILE HANDLER] Un nombre de " << m_data_array->size() << " labels ont été lus et stockés avec succès" << std::endl;
    } else
    { 
        std::cerr << "[FILE HANDLER] Erreur dans l'ouverture du fichier [Labels]" << std::endl;
        exit(1);
    }
}

void Handler::split_data()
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

void Handler::count_classes()
{
    int count = 0;
    for(unsigned i = 0; i < m_data_array->size(); i++)
    {
        uint8_t label_brut = m_data_array->at(i)->get_label();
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

uint32_t Handler::convert_to_little_endian(const unsigned char* bytes)
{
    return (uint32_t)((bytes[0] << 24) |
                      (bytes[1] << 16) |
                      (bytes[2] << 8)  |
                      (bytes[3]));
}

std::vector<Data*>* Handler::get_traning_data()
{
    return m_training_data;
}

std::vector<Data*>* Handler::get_test_data()
{
    return m_test_data;
}

std::vector<Data*>* Handler::get_validation_data()
{
    return m_validation_data;
}

uint8_t Handler::get_label_from_enum(int enum_label)
{
    return m_enum_to_label[enum_label];
}*/