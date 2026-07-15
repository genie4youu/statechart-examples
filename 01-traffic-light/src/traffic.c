/*
 * traffic.c — 신호등 FSM 구현
 *
 * 매 tick 현재 State 에 머문 시간을 올리고,
 * 그 State 의 지속 시간에 도달하면 다음 State 로 전이하며 카운터를 리셋한다.
 */
#include "traffic.h"

void traffic_init(Traffic *t)
{
    t->state          = TL_GREEN;
    t->ticks_in_state = 0;
}

void traffic_step(Traffic *t)
{
    t->ticks_in_state++;

    switch (t->state) {

    case TL_GREEN:
        if (t->ticks_in_state >= GREEN_TICKS) {
            t->state          = TL_YELLOW;
            t->ticks_in_state = 0;
        }
        break;

    case TL_YELLOW:
        if (t->ticks_in_state >= YELLOW_TICKS) {
            t->state          = TL_RED;
            t->ticks_in_state = 0;
        }
        break;

    case TL_RED:
        if (t->ticks_in_state >= RED_TICKS) {
            t->state          = TL_GREEN;
            t->ticks_in_state = 0;
        }
        break;
    }
}

const char *traffic_state_name(const Traffic *t)
{
    switch (t->state) {
    case TL_GREEN:  return "Green";
    case TL_YELLOW: return "Yellow";
    case TL_RED:    return "Red";
    default:        return "?";
    }
}
