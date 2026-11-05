#pragma once
#include<iostream>
#include<string>

using std::cout;
using std::cin;
using std::string;

class Timer
{
    private:
        int ticks_left = 0;
        string name;
        bool repeat = false;
    public:
        void tick();
        int get_ticks_left();
        string get_name();
        Timer(int ticks, string _name, bool _repeat): ticks_left(ticks), name(_name), repeat(_repeat) {};
        Timer(int ticks, string _name): ticks_left(ticks), name(_name) {};
        ~Timer();
};