/*
 * debounce.c — debounce FSM 구현
 *
 * 한 스텝에 raw 입력 한 샘플을 받아 State 를 전이시킨다.
 * WaitHigh / WaitLow 에서 새 값이 유지되면 count 를 올리고,
 * 튀어서 옛 값으로 돌아가면 count 를 버리고 안정 State 로 되돌아간다.
 */
#include "debounce.h"

void debounce_init(Debounce *d)
{
    d->state = DB_LOW;
    d->count = 0;
}

void debounce_step(Debounce *d, bool raw)
{
    switch (d->state) {

    case DB_LOW:
        /* 안정적으로 0. 1 이 처음 들어오면 확정 대기로. */
        if (raw) {
            d->state = DB_WAIT_HIGH;
            d->count = 1;
        }
        break;

    case DB_WAIT_HIGH:
        if (raw) {
            d->count++;
            if (d->count >= DEBOUNCE_N) {
                d->state = DB_HIGH;   /* N 샘플 유지 -> 확정 */
                d->count = 0;
            }
        } else {
            d->state = DB_LOW;        /* 튐 -> 없던 일로 */
            d->count = 0;
        }
        break;

    case DB_HIGH:
        /* 안정적으로 1. 0 이 처음 들어오면 확정 대기로. */
        if (!raw) {
            d->state = DB_WAIT_LOW;
            d->count = 1;
        }
        break;

    case DB_WAIT_LOW:
        if (!raw) {
            d->count++;
            if (d->count >= DEBOUNCE_N) {
                d->state = DB_LOW;    /* N 샘플 유지 -> 확정 */
                d->count = 0;
            }
        } else {
            d->state = DB_HIGH;       /* 튐 -> 없던 일로 */
            d->count = 0;
        }
        break;
    }
}

bool debounce_output(const Debounce *d)
{
    /* WaitLow 는 아직 High 에서 내려오는 중이라 출력은 1 을 유지한다.
       WaitHigh 는 아직 Low 라 출력 0 을 유지한다. */
    return (d->state == DB_HIGH) || (d->state == DB_WAIT_LOW);
}

const char *debounce_state_name(const Debounce *d)
{
    switch (d->state) {
    case DB_LOW:       return "Low";
    case DB_WAIT_HIGH: return "WaitHigh";
    case DB_HIGH:      return "High";
    case DB_WAIT_LOW:  return "WaitLow";
    default:           return "?";
    }
}
