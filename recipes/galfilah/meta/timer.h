/* timer.h - Active HTML / module timer helper declarations. */
#ifndef TIMER_H
#define TIMER_H

#include "galfilah_int.h"

class timer {
public:
    unsigned long limit;        /* 00 */
    unsigned long accum;        /* 04 */
    unsigned long startTick;    /* 08 */

    timer(unsigned long ms);
    void set(unsigned long ms);
    bool start();
    bool check();
    void reset();
};

#endif /* TIMER_H */
