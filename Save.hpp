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
        void save(Game game);
        void add_attribute(const string name, fstream& file);
        void add_property(const string name, const string value, fstream& file);
        void add_property(const string value, fstream& file);
        bool file_is_empty(const string file_name);
        string get_attribute(string& save_text);
        string get_property_name(string& save_text);
        string get_property_value(string& save_text);
        Game load();
};