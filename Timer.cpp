#include "Timer.hpp"

void Timer::tick()
{
    if(ticks_left > 0)
    {
        ticks_left--;
    }
    else if(repeat)
    {
        reset();
    }
}
void Timer::set_time(unsigned int time)
{
    max_ticks = time;
}
void Timer::reset()
{
    ticks_left = max_ticks;
}
int Timer::get_ticks_left() {return ticks_left;};
string Timer::get_name() {return name;};

Timer::~Timer(){};