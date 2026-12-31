/* timer.h - Active HTML / module timer helper declarations. */
#ifndef TIMER_H
#define TIMER_H

#include "galgsbl.h"

class Timer {
public:
    unsigned long limit;
    unsigned long accum;
    unsigned long startTick;

    Timer();
    Timer(unsigned long ms);
    void set(unsigned long ms);
    bool start();
    bool check();
    void reset();
};

#endif /* TIMER_H */
