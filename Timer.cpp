#include "Timer.hpp"

void Timer::tick()
{
    ticks_left--;
    if(ticks_left <= 0)
    {
        this->~Timer();
    }
}
int Timer::get_ticks_left() {return ticks_left;};
string Timer::get_name() {return name;};

Timer::~Timer(){};