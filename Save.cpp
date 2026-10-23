#include "Save.hpp"
#include "Global.hpp"


void Save_manager::save(Game game)
{
    string temp_save_name = "save";
    int file_number = 0;
    while(!file_is_empty(temp_save_name + to_string(file_number)))
    {
        file_number++;
    }
    
    temp_save_name += to_string(file_number);
    
    fstream save_stream("Saves/"+ temp_save_name +".txt", std::ios::app);
    
    //TODO: save system Attribute{Property"value",Property"Value"}
    
    
    
    save_stream.close();
}

void Save_manager::add_attribute(const string name, fstream& file)
{
    file << name + "{";
}
void Save_manager::add_property(const string name, const string value, fstream& file)
{
    file << name + "\"" + value + "\"";
}
void Save_manager::add_property(const string value, fstream& file)
{
    file << "\"" + value + "\"";
}
bool Save_manager::file_is_empty(const string filename)
{
    fstream file_check_stream("Saves/" + filename + ".txt", std::ios::in);
    string temp;
    if (getline(file_check_stream, temp))
    {
        return false;
    }
    return true;
    file_check_stream.close();
}
void Save_manager::load()
{
    //Dummy code, filename will be chosen by user
    fstream load_stream("Saves/test.txt");
    string text = "";
    while (getline(load_stream, text))
    {
    }
    
    load_stream.close();
    cout << text << "\n";
}
void Save_manager::save_data_to_file()
{
    
}
void Save_manager::get_data_from_file()
{
    
}


