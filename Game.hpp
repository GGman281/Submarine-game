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
        
        const int TICKS_PER_CYCLE = 20;
    public:
        //Game interaction related
        void Welcome();
        void start();
        void play();
        void mine();
        void wait(int time_tick);
        void check_vein();
        void tutorial_options(string answer);
        
        // Game engine related
        Game();
        void load_game(int time_ticks, int time_cycles, Recource load_recource, vector<Timer> load_timers, Player load_player, vector<Active_craft_timer> active_crafts);
        void set_choice(string choice);
        void choice_error();
        void prompt_choice();
        void add_tick(int amount);
        void show_time();
        void regenerate_recource();
        void finish_craft(Craft_item _craft_item);
        
        bool timer_exists(const string name);
        bool can_mine();
        
        int get_tick();
        int get_cycle();
        
        Timer& get_mining_timer();
        
        string get_choice();
        
        Recource get_current_recource();
        
        Player get_player();
        
};