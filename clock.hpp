#ifndef CLOCK
#define CLOCK

class Clock {
    private:
        int time_;
    public:
        Clock ();
        int getTime();
        void setTime(int time);
        void increaseTime();
};

#endif