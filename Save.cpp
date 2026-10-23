#include "Save.hpp"
#include "Global.hpp"
#include "Recources.hpp"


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
    
    // save system Attribute{Property"value",Property"Value"}
    // name [ how_it's_saved ]
    
    
    // Game
    // time [ time{ticks"tick",cycles"cycle"} ]
    add_attribute("time", save_stream);
    add_property("ticks", to_string(game.get_tick()), save_stream);
    save_stream << ",";
    add_property("cycles", to_string(game.get_cycle()), save_stream);
    save_stream << "}";
    
    // current recource: [ current recource{id"id",health"hp"} ]
    add_attribute("current recource", save_stream);
    add_property("id", game.get_current_recource().get_id(), save_stream);
    save_stream << ",";
    add_property("health", to_string(game.get_current_recource().get_hp()), save_stream);
    save_stream << "}";
    
    // mining: [ mining{can_mine"true/false",next_mine_ticks"ticks",next_mine_cycles"cycles"}]
    add_attribute("mining recource", save_stream);
    if(game.can_mine())
    {
        add_property("can_mine", "true", save_stream);
    }
    else
    {
        add_property("can_mine", "false", save_stream);
    }
    save_stream << ",";
    add_property("next_mine_ticks", to_string(game.get_mining_tick()), save_stream);
    save_stream << ",";
    add_property("next_mine_cycles", to_string(game.get_mining_cycle()), save_stream);
    save_stream << "}";
    
    
    // Player
    // inventory [ inventory{item{id"id",amount"amount"}item{id"id",amount"amount"}item{id"id",amount"amount"}}]
    add_attribute("inventory", save_stream);
    vector<Item> temp_inventory = game.get_player().get_inventory();
    for(int i = 0; i < temp_inventory.size(); i++)
    {
        add_attribute("item" + to_string(i), save_stream);
        add_property("id", temp_inventory[i].get_id(), save_stream);
        save_stream << ",";
        add_property("amount", to_string(temp_inventory[i].get_amount()), save_stream);
        save_stream << "}";
    }
    save_stream << "}";
    
    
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
    file_check_stream.close();
    return true;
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


