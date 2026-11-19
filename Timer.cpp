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
void Timer::set_ticks(unsigned int _ticks_left)
{
    ticks_left = _ticks_left;
}
void Timer::reset()
{
    ticks_left = max_ticks;
}

int Timer::get_ticks_left() {return ticks_left;};
int Timer::get_max_ticks() {return max_ticks;};
string Timer::get_name() {return name;};
bool Timer::get_repeat() {return repeat;};

Timer::~Timer(){};