/*
 * watchdog.c — heartbeat 타임아웃 워치독 구현
 */
#include "watchdog.h"

void watchdog_init(Watchdog *w)
{
    w->state   = WD_IDLE;
    w->elapsed = 0;
}

void watchdog_step(Watchdog *w, bool kick, bool reset)
{
    switch (w->state) {

    case WD_IDLE:
        /* 첫 kick 이 오면 감시를 시작한다. */
        if (kick) {
            w->state   = WD_MONITORING;
            w->elapsed = 0;
        }
        break;

    case WD_MONITORING:
        if (kick) {
            w->elapsed = 0;              /* 살아 있다. 카운터 리셋 */
        } else {
            w->elapsed++;
            if (w->elapsed >= WATCHDOG_TIMEOUT) {
                w->state = WD_FAULT;     /* 제때 안 왔다 */
            }
        }
        break;

    case WD_FAULT:
        /* reset 을 받아야 빠져나온다. kick 만으로는 안 나온다.
           reset 이 kick 보다 우선이다. */
        if (reset) {
            w->state   = WD_IDLE;
            w->elapsed = 0;
        }
        break;
    }
}

bool watchdog_is_fault(const Watchdog *w)
{
    return w->state == WD_FAULT;
}

const char *watchdog_state_name(const Watchdog *w)
{
    switch (w->state) {
    case WD_IDLE:       return "Idle";
    case WD_MONITORING: return "Monitoring";
    case WD_FAULT:      return "Fault";
    default:            return "?";
    }
}
