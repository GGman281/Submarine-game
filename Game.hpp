#pragma once
#include<iostream>
#include<string>
#include<cstdlib>
#include"Recources.hpp"
#include"Player.hpp"
#include"Global.hpp"

using std::cout;
using std::cin;
using std::vector;
using std::string;

class Game
{
    private:
        string current_choice = "";
        Recource current_recource;
        Player player;
    public:
        void Welcome();
        void set_choice(string choice);
        void choice_error();
        void prompt_choice();
        void tutorial_options(string answer);
        void play();
        Game();
        string get_choice();
};