/*
 * traffic.h — 신호등 FSM (시간 기반 State 전이)
 *
 * State 세 개가 정해진 시간이 지나면 다음으로 넘어간다.
 * 가장 기본적인 State / Transition, 그리고 "시간이 지나면 전이"를 보여준다.
 *
 *   Green --(GREEN_TICKS 경과)--> Yellow --(YELLOW_TICKS 경과)--> Red
 *     ^                                                            |
 *     +---------------------- (RED_TICKS 경과) --------------------+
 *
 * Stateflow 라면 Transition 에 `after(N, tick)` 을 다는 패턴을,
 * 여기서는 State 안에 머문 tick 수를 세는 카운터로 옮겼다.
 */
#ifndef TRAFFIC_H
#define TRAFFIC_H

/* 각 State 에 머무는 tick 수 */
#define GREEN_TICKS  3
#define YELLOW_TICKS 1
#define RED_TICKS    2

typedef enum {
    TL_GREEN,
    TL_YELLOW,
    TL_RED
} TrafficState;

typedef struct {
    TrafficState state;
    int          ticks_in_state;  /* 현재 State 에 머문 tick 수 */
} Traffic;

/* Green 에서 시작 */
void traffic_init(Traffic *t);

/* 한 tick 진행. 필요하면 다음 State 로 전이한다. */
void traffic_step(Traffic *t);

/* 현재 State 이름 */
const char *traffic_state_name(const Traffic *t);

#endif /* TRAFFIC_H */
