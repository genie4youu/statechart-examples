/*
 * watchdog.h — heartbeat 타임아웃 감지 워치독 FSM
 *
 * 감시 대상은 살아 있는 동안 주기적으로 heartbeat(kick)를 보낸다.
 * 워치독은 마지막 kick 이후 흐른 시간을 세다가, 정해진 시간 안에
 * 다음 kick 이 오지 않으면 Fault 로 넘어간다.
 *
 * Stateflow 라면 Transition 에 `after(TIMEOUT, tick)` 을 다는 패턴을,
 * 여기서는 tick 을 세는 카운터로 옮겼다.
 *
 *              kick                after(TIMEOUT) 동안 kick 없음
 *   Idle ------------> Monitoring --------------------------------> Fault
 *    ^                  |     ^                                        |
 *    |                  | kick| (카운터 리셋)                           |
 *    |                  +-----+                                        |
 *    +--------------------- reset -----------------------------------+
 *
 * - Idle       : 아직 감시 시작 전. 첫 kick 을 기다린다.
 * - Monitoring : 감시 중. 매 tick 카운터를 올리고, kick 이 오면 0 으로 리셋.
 * - Fault      : 타임아웃. reset 을 받기 전까지 머문다.
 */
#ifndef WATCHDOG_H
#define WATCHDOG_H

#include <stdbool.h>

/* 마지막 kick 이후 이 tick 수까지 kick 이 없으면 Fault */
#define WATCHDOG_TIMEOUT 5

typedef enum {
    WD_IDLE,        /* 첫 kick 대기 */
    WD_MONITORING,  /* 감시 중 */
    WD_FAULT        /* 타임아웃 발생 */
} WatchdogState;

typedef struct {
    WatchdogState state;
    int           elapsed;  /* 마지막 kick 이후 흐른 tick 수 */
} Watchdog;

/* 초기 상태(Idle)로 되돌린다 */
void watchdog_init(Watchdog *w);

/*
 * 한 tick 을 진행한다.
 *   kick  : 이 tick 에 heartbeat 가 왔는가
 *   reset : 이 tick 에 fault 를 해제(reset)하라는 신호가 왔는가
 *
 * 우선순위: reset 이 kick 보다 먼저다 (Fault 에서 빠져나오는 게 우선).
 */
void watchdog_step(Watchdog *w, bool kick, bool reset);

/* 지금 Fault 인가 */
bool watchdog_is_fault(const Watchdog *w);

/* 현재 State 이름 (로그/디버그용) */
const char *watchdog_state_name(const Watchdog *w);

#endif /* WATCHDOG_H */
