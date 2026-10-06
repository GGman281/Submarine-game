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
        int choice;
    public:
        void set_choice(int choice_number);
        void prompt_menu_choice();
        void welcome();
        void choice_error();
        int get_choice();
};