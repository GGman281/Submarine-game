#pragma once
#include<iostream>
#include<string>

using std::cout;
using std::cin;
using std::vector;
using std::string;

class Game
{
    private:
        string current_choice = "";
    public:
        void Welcome();
        void set_choice(string choice);
        void choice_error();
        string get_choice();
};