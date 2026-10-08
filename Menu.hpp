#pragma once
#include<iostream>
#include<vector>
#include<string>
#include "Global.hpp"

using std::cout;
using std::cin;
using std::string;
using std::vector;

class Menu
{
    private:
        string choice;
    public:
        void set_choice(string user_choice);
        void prompt_menu_choice();
        void welcome();
        void choice_error();
        void get_answer();
        string get_choice();
        ~Menu();
};