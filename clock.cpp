#include "clock.hpp"

Clock::Clock () {
    time_ = 0;
}
int Clock::getTime() {
    return time_;
}
void Clock::setTime(int time) {
    time_ = time;
}
void Clock::increaseTime() {
    time_++;
}