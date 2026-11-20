#include "Save.hpp"
#include "Global.hpp"
#include "Recources.hpp"
#include "Player.hpp"
#include "Items.hpp"
#include "Timer.hpp"



// save-related functions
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
    add_property("cycles", to_string(game.get_cycle()), save_stream);
    save_stream << "}";
    
    // current recource: [ current recource{id"id",health"hp"} ]
    add_attribute("current recource", save_stream);
    add_property("id", game.get_current_recource().get_id(), save_stream);
    add_property("health", to_string(game.get_current_recource().get_hp()), save_stream);
    save_stream << "}";
    
    // timers: [ timers{timer_name{amount_of_ticks"ticks left",max_ticks"max ticks",name"name",repeat"repeat}}  ]
    add_attribute("timers", save_stream);
    for(int i = 0; i < timers.size(); i++)
    {
        if(timers[i].get_name() == "notfound")
        {
            continue;
        }
        add_attribute(timers[i].get_name(), save_stream);
        add_property("amount_of_ticks", to_string(timers[i].get_ticks_left()), save_stream);
        add_property("max_ticks", to_string(timers[i].get_max_ticks()), save_stream);
        add_property("name", timers[i].get_name(), save_stream);
        add_property("repeat", to_string(timers[i].get_repeat()), save_stream);
        save_stream << "}";
    }
    save_stream << "}";
    
    // Craft timers: craft_timers{craft_result_name{amount_of_ticks"amount"}}
    add_attribute("craft_timers", save_stream);
    for(int i = 0; i < craft_timers.size(); i++)
    {
        add_attribute(craft_timers[i].recipe.get_result().get_name(), save_stream);
        add_property("amount_of_ticks", to_string(craft_timers[i].timer.get_ticks_left()), save_stream);
        save_stream << "}";
    }
    save_stream << "}";
    
    
    // Player
    // inventory [ inventory{item{id"id",amount"amount"}item{id"id",amount"amount"}item{id"id",amount"amount"}}]
    add_attribute("inventory", save_stream);
    vector<Item> temp_inventory = game.get_player().get_inventory();
    for(int i = 0; i < temp_inventory.size(); i++)
    {
        add_attribute("item" + to_string(i), save_stream);
        add_property("id", temp_inventory[i].get_id(), save_stream);
        add_property("amount", to_string(temp_inventory[i].get_amount()), save_stream);
        save_stream << "}";
    }
    save_stream << "}";
    
    
    save_stream.close();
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





// load-related functions
Game Save_manager::load()
{
    directory_iterator dir("Saves/");
    vector<string> save_files;
    for(const directory_entry& entry : dir)
    {
        if(!entry.is_regular_file())
        {
            continue;
        }
        if(entry.path().extension() == ".txt")
        {
            save_files.push_back(entry.path().filename().string());
        }
    }
    
    
    string save_file = "";
    if(save_files.size() == 1)
    {
        save_file = save_files[0];
    }
    else
    {
        bool correct_option = false;
        while(!correct_option)
        {
            try
            {
                clear();
                int option;
                display_options_vertical(save_files);
                cout << "Choose option: ";
                cin >> option;
                option--;
                
                if(option < 0 || option >= save_files.size())
                {
                    throw std::exception();
                }
                
                save_file = save_files[option];
                
                correct_option = true;
            }
            catch(const std::exception& e)
            {
                std::cerr << e.what() << '\n';
                cin.clear();
                cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');  
                cout << "Try again.\n";
            }
        }
    }
    
    string save_text;
    fstream load_stream("Saves/" + save_file);
    while (getline(load_stream, save_text)){}
    load_stream.close();
    
    int game_tick = 0;
    int game_cycle = 0;
    
    string game_current_recource_id = "";
    float game_current_recource_hp = 0;
    
    vector<Timer> load_timers;
    
    vector<Active_craft_timer> pending_crafts;
    Player load_player;
    
    while(save_text.length() != 0)
    {
        string attribute = get_attribute(save_text);
        if(attribute == "time")
        {
            vector<string> property_values; // ticks, cycles
            while(save_text[0] != '}')
            {
                cout << "Getting " << get_property_name(save_text) << "\n";
                property_values.push_back(get_property_value(save_text));
            }
            game_tick = std::stoi(property_values[0]);
            game_cycle = std::stoi(property_values[1]);
            
        }
        else if(attribute == "current recource")
        {
            vector<string> property_values; // id, health
            while(save_text[0] != '}')
            {
                cout << "Getting current recource " << get_property_name(save_text) << "\n";
                property_values.push_back(get_property_value(save_text));
            }
            game_current_recource_id = property_values[0];
            game_current_recource_hp = std::stof(property_values[1]);
        }
        else if(attribute == "timers")
        {
            
            while(save_text[0] != '}')
            {
                int ticks_left = 0;
                int max_ticks = 0;
                string name;
                bool repeat = false;
                
                cout << "Getting timer: " << get_attribute(save_text) << ":\n";
                vector<string> property_values; // time_left, time_max, name, repeat
                while(save_text[0] != '}')
                {
                    cout << "Getting " << get_property_name(save_text) << "\n";
                    property_values.push_back(get_property_value(save_text));
                }
                
                ticks_left = std::stoi(property_values[0]);
                max_ticks = std::stoi(property_values[1]);
                name = property_values[2];
                if(property_values[3] == "1")
                {
                    repeat = true;
                }
                Timer temp_timer(ticks_left, name, repeat);
                temp_timer.set_time(max_ticks);
                
                load_timers.push_back(temp_timer);
                
                save_text.erase(0, 1); // remove timer's }
            }
        }
        else if(attribute == "craft_timers")
        {
            if(craft_items.size() == 0)
            {
                Craft_Manager cm;
                cm.load_crafts();
            }
            
            while(save_text[0] != '}')
            {
                cout << "Craft name: " << get_attribute(save_text) << "\n";
                
                cout << "Getting " << get_property_name(save_text) << "\n";
                int time = std::stoi(get_property_name(save_text));
                
                
                for(int i = 0; i < craft_items.size(); i++)
                {
                    if(craft_items[i].get_result().get_name() == attribute)
                    {
                        Active_craft_timer temp_act(craft_items[i]);
                        temp_act.timer.set_ticks(time);
                        pending_crafts.push_back(temp_act);
                        save_text.erase(0, 1); // erase craft item's } character
                        break;
                    }
                }
            }
            save_text.erase(0, 1); // erase craft_timers } character
        }
        else if(attribute == "inventory")
        {
            while(save_text.length() > 1)
            {
                cout << "Item slot: " << get_attribute(save_text) << "\n";
                
                cout << "Getting " << get_property_name(save_text) << "\n";
                string item_id = get_property_name(save_text);
                cout << "Getting " << get_property_name(save_text) << "\n";
                int item_amount = std::stoi(get_property_value(save_text));
                
                
                for(int i = 0; i < item_patterns.size(); i++)
                {
                    if(item_patterns[i].get_id() == item_id)
                    {
                        Item load_item = item_patterns[i];
                        load_item.set_amount(item_amount);
                        load_player.set_item(load_item);
                        save_text.erase(0, 1); // erase item's } character
                        break;
                    }
                }
            }
        }
        else
        {
            cout << "couldn't fetch attribute: " << attribute << "\n";
        }
        // remove the lastest "}" 
        save_text.erase(0, 1);
    }
    
    int recource_numeric_position_in_pattern = 0;
    for(int i = 0; i < recource_patterns.size(); i++)
    {
        if(recource_patterns[i].get_id() == game_current_recource_id)
        {
            recource_numeric_position_in_pattern = i;
            break;
        }
    }
    
    Recource load_current_recource = recource_patterns[recource_numeric_position_in_pattern];
    load_current_recource.set_custom_hp(game_current_recource_hp);
    load_current_recource.set_player(&load_player);
    
    Game loaded_game;
    loaded_game.load_game(game_tick, game_cycle, load_current_recource, load_timers, load_player, pending_crafts);
    
    return loaded_game;
}

string Save_manager::get_attribute(string& save_text)
{
    string attribute = "";
    while(save_text[0] != '{')
    {
        attribute += save_text[0];
        save_text.erase(0, 1);
    }
    save_text.erase(0, 1); //erase { character
    return attribute;
}

string Save_manager::get_property_name(string& save_text)
{
    string property_name = "";
    while(save_text[0] != '"')
    {
        property_name += save_text[0];
        save_text.erase(0, 1);
    }
    save_text.erase(0, 1); // erase first " character
    return property_name;    
}
string Save_manager::get_property_value(string& save_text)
{
    string property_value = "";
    while(save_text[0] != '"')
    {
        property_value += save_text[0];
        save_text.erase(0, 1);
        
    }
    save_text.erase(0, 1); // erase last " character
    return property_value;
}