#pragma once
#include<iostream>
#include<string>

using std::cout;
using std::cin;
using std::string;

class Timer
{
    private:
        unsigned int ticks_left = 0;
        unsigned int max_ticks = 0;
        string name;
        bool repeat = false;
    public:
        void tick();
        void set_time(unsigned int time);
        void set_ticks(unsigned int _ticks_left);
        void reset();
        int get_ticks_left();
        int get_max_ticks();
        string get_name();
        bool get_repeat();
        Timer(int ticks, string _name, bool _repeat): ticks_left(ticks), max_ticks(ticks), name(_name), repeat(_repeat) {};
        Timer(int ticks, string _name): ticks_left(ticks), max_ticks(ticks), name(_name) {};
        ~Timer();
};