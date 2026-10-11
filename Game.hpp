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
        int tick = 0;
        int cycle = 0;
    public:
        void Welcome();
        void set_choice(string choice);
        void choice_error();
        void prompt_choice();
        void tutorial_options(string answer);
        void add_tick(int amount);
        int get_tick();
        int get_cycle();
        void play();
        void mine();
        void wait(int time_tick);
        Game();
        string get_choice();
};