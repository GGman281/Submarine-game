#pragma once
#include<iostream>
#include<vector>
#include<string>

using std::cout;
using std::cin;
using std::string;
using std::vector;

class Menu
{
    private:
        string choice;
    public:
        void welcome();
        void prompt_menu_choice();
        void get_answer();
        void set_choice(string user_choice);
        void choice_error();
        string get_choice();
        ~Menu();
};