#pragma once
#include<iostream>
#include<vector>
#include<string>
#include "Items.hpp"
#include "Recources.hpp"
#include "Craft.hpp"
#include "Timer.hpp"

using std::cout;
using std::vector;
using std::string;

extern Timer error_timer_not_found;


const vector<Item> item_patterns = 
{
    Item("rock", "Rock", 0),
    Item("ore_iron", "Iron", 0),
    Item("ore_copper", "Copper", 0),
    Item("coal", "Coal", 0)
};

extern vector<Craft_item> craft_items;
extern vector<Timer> timers;

struct Active_craft_timer
{
  Timer timer;
  Craft_item recipe;
  Active_craft_timer(Craft_item _recipe) : recipe(_recipe), timer(_recipe.get_craft_time(), _recipe.get_result().get_name()) {}  
};

extern vector<Active_craft_timer> craft_timers;

const string craft_items_buff_type[] = 
{
    "Damage",
    "Mining speed"
};


const vector<Recource> recource_patterns = 
{ // Recource(string _id, string _name, float _hp, float _toughness, Item _item, int min = -1, int max = -1);
    Recource("stone", "Stone vein", 10, 1, item_patterns[0], 1, 5),
    Recource("iron", "Iron vein", 15, 1.2, item_patterns[1], 1, 4),
    Recource("copper", "Copper vein", 20, 2, item_patterns[2], 1, 3),
    Recource("coal", "Coal vein", 10, 1.5, item_patterns[3], 1, 3)
};





// vectors
void display_options_horizontal(vector<string> options = {}, vector<string> non_standard_characters = {});
void display_options_vertical(vector<string> options = {}, vector<string> non_standard_characters = {});

//two arrays
template<size_t options_length, size_t non_standard_characters_length>
void display_options_horizontal(const string (&options)[options_length], const string (&non_standard_characters)[non_standard_characters_length])
{
    if(options_length < non_standard_characters_length)
    {
        cout << "Display error \nOptions size: " << options_length << "\nNon_standard_character size:" << non_standard_characters_length;
        return;
    }
    
    if(non_standard_characters_length == 0)
    {
        for(int i = 0; i < options_length; i++)
        {
            cout << i+1 << ") " << options[i];
            if(i == options_length - 1)
            {
                return; //change to break if new code gets added after this for loop
            }
            cout << "  |  ";
        }
    }
    else
    {
        for(int i = 0; i < options_length; i++)
        {
            cout << non_standard_characters[i] << ") " << options[i];
            if(i == options_length - 1)
            {
                return; //change to break if new code gets added after this for loop
            }
            cout << "  |  ";
        }
    }
}

template<size_t options_length, size_t non_standard_characters_length>
void display_options_vertical(const string (&options)[options_length], const string (&non_standard_characters)[non_standard_characters_length])
{
    if(options_length == 0 || options_length < non_standard_characters_length)
    {
        cout << "Display error \nOptions size: " << options_length << "\nNon_standard_character size:" << non_standard_characters_length;
        return;
    }
    
    if(non_standard_characters_length == 0)
    {
        for(int i = 0; i < options_length; i++)
        {
            cout << i+1 << ") " << options[i] << "\n";
        }
    }
    else
    {
        for(int i = 0; i < options_length; i++)
        {
            cout << non_standard_characters[i] << ") " << options[i] << "\n";
        }
    }
}


// only options array
template<size_t options_length>
void display_options_horizontal(const string (&options)[options_length])
{
    for(int i = 0; i < options_length; i++)
    {
        cout << i+1 << ") " << options[i];
        if(i == options_length - 1)
        {
            return; //change to break if new code gets added after this for loop
        }
        cout << "  |  ";
    }
}

template<size_t options_length>
void display_options_vertical(const string (&options)[options_length])
{
    for(int i = 0; i < options_length; i++)
    {
        cout << i+1 << ") " << options[i] << "\n";
    }
}

void clear();











