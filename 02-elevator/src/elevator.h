/*
 * elevator.h — 엘리베이터 FSM (계층 State)
 *
 * 계층(hierarchy)을 보여주는 예제다. 바깥 State 는 두 개다.
 *
 *   Idle    : 멈춰서 요청을 기다린다.
 *   Moving  : 이동 중. 그 안에 자식 State 가 둘 있다.
 *               GoingUp   : 위로
 *               GoingDown : 아래로
 *
 *        요청(target != current)                도착(current == target)
 *   Idle ----------------------> Moving --------------------------------> Idle
 *                                  |
 *                                  +-- GoingUp   (target > current)
 *                                  +-- GoingDown (target < current)
 *
 * 계층의 이점: "이동 중 도착하면 Idle 로" 라는 Transition 을 바깥(Moving)에
 * 한 번만 그리면 GoingUp / GoingDown 어느 자식에 있든 적용된다.
 * 자식마다 "도착하면 Idle" 을 반복해 그릴 필요가 없다.
 */
#ifndef ELEVATOR_H
#define ELEVATOR_H

#include <stdbool.h>

#define FLOOR_MIN 1
#define FLOOR_MAX 10

typedef enum {
    EV_IDLE,
    EV_MOVING
} EvState;

typedef enum {
    DIR_NONE,
    DIR_UP,
    DIR_DOWN
} EvDir;         /* Moving 의 자식 State 에 해당 */

typedef struct {
    EvState state;
    EvDir   dir;      /* state == MOVING 일 때만 의미 있음 */
    int     current;  /* 현재 층 */
    int     target;   /* 목표 층 */
} Elevator;

/* start 층에서 Idle 로 시작 */
void elevator_init(Elevator *e, int start_floor);

/* 목표 층 요청. 범위를 벗어나면 무시된다. */
void elevator_request(Elevator *e, int floor);

/* 한 tick 진행. Moving 이면 목표 쪽으로 한 층 이동한다. */
void elevator_step(Elevator *e);

/* 현재 State 이름 ("Idle" / "Moving:Up" / "Moving:Down") */
const char *elevator_state_name(const Elevator *e);

#endif /* ELEVATOR_H */
