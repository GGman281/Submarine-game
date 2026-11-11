#pragma once
#include<fstream>
#include<iostream>
#include<string>
#include<vector>
#include<filesystem>
#include<limits>
#include "Game.hpp"

using std::fstream;
using std::string;
using std::cout;
using std::getline;
using std::to_string;
using std::vector;

namespace filesystem = std::filesystem;
using filesystem::directory_iterator;
using filesystem::directory_entry;

class Save_manager
{
    public:
        // save-related functions
        void save(Game game);
        bool file_is_empty(const string file_name);
        void add_attribute(const string name, fstream& file);
        void add_property(const string name, const string value, fstream& file);
        void add_property(const string value, fstream& file);
        
        // load-related functions
        Game load();
        string get_attribute(string& save_text);
        string get_property_name(string& save_text);
        string get_property_value(string& save_text);
};