#include "TimerH.h"


Timer::Timer() : length(0) {} // Constructor to initialize length

void Timer::StartTimer(float length) {
    this->length = length;
}

void Timer::UpdateTimer() {
    if (length > 0) {
        length -= GetFrameTime();
    }
}

bool Timer::TimerDone() {
    return length <= 0;
}

/*
void Timer::StartTimer(Timer* timer, float length)
{
    if (timer != NULL)
    {
        timer->length = length;
    }
}
void Timer::UpdateTimer(Timer* timer)
{
    if (timer != NULL && timer->length > 0)
    {
        timer->length -= GetFrameTime();
    }
}
bool Timer::TimerDone(Timer* timer)
{
    if (timer != NULL)
    {
        return timer->length <= 0;
    }
    return false;
}*/
