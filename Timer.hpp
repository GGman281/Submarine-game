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
};