#pragma once
#include<iostream>
#include<string>
#include<cstdlib>
#include<math.h>
#include<ctime>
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
        int mining_available_in_ticks = 0;
        int mining_available_in_cycles = 0;
        bool mining = false;
        
        const int TICKS_PER_CYCLE = 20;
    public:
        Game();
        void load_game(
        
        int time_ticks,
        int time_cycles,    
        
        Recource load_recource,
        
        bool can_mine, 
        int ticks_till_mine,
        int cycles_till_mine,
        
        Player load_player);
    
        void Welcome();
        void set_choice(string choice);
        void choice_error();
        void prompt_choice();
        void tutorial_options(string answer);
        void add_tick(int amount);
        void show_time();
        void start();
        void play();
        void mine();
        void wait(int time_tick);
        void check_vein();
        void regenerate_recource();
        
        bool timer_exists(const string name);
        bool can_mine();
        
        int get_tick();
        int get_cycle();
        int get_mining_tick();
        int get_mining_cycle();
        
        
        string get_choice();
        
        Recource get_current_recource();
        
        Player get_player();
        
};