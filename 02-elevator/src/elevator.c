/*
 * elevator.c — 계층 State 엘리베이터 구현
 *
 * 바깥 State(Idle / Moving)를 먼저 처리하고, Moving 안에서
 * 자식 State(GoingUp / GoingDown)의 동작을 처리한다.
 */
#include "elevator.h"

void elevator_init(Elevator *e, int start_floor)
{
    if (start_floor < FLOOR_MIN) start_floor = FLOOR_MIN;
    if (start_floor > FLOOR_MAX) start_floor = FLOOR_MAX;

    e->state   = EV_IDLE;
    e->dir     = DIR_NONE;
    e->current = start_floor;
    e->target  = start_floor;
}

void elevator_request(Elevator *e, int floor)
{
    if (floor < FLOOR_MIN || floor > FLOOR_MAX) {
        return;  /* 범위 밖 요청은 무시 */
    }
    e->target = floor;

    /* Idle 이고 목표가 현재와 다르면 Moving 으로 진입하면서
       방향(자식 State)을 정한다. */
    if (e->state == EV_IDLE && e->target != e->current) {
        e->state = EV_MOVING;
        e->dir   = (e->target > e->current) ? DIR_UP : DIR_DOWN;
    }
}

void elevator_step(Elevator *e)
{
    if (e->state != EV_MOVING) {
        return;  /* Idle 이면 할 일 없음 */
    }

    /* 바깥(Moving)의 공통 규칙: 도착하면 Idle 로.
       계층이 없으면 GoingUp/GoingDown 각각에 이 검사를 넣어야 한다. */
    if (e->current == e->target) {
        e->state = EV_IDLE;
        e->dir   = DIR_NONE;
        return;
    }

    /* 자식 State 의 동작: 방향대로 한 층 이동 */
    if (e->dir == DIR_UP) {
        e->current++;
    } else if (e->dir == DIR_DOWN) {
        e->current--;
    }

    /* 이동 후 도착했으면 이번 tick 에 바로 Idle 로 내린다. */
    if (e->current == e->target) {
        e->state = EV_IDLE;
        e->dir   = DIR_NONE;
    }
}

const char *elevator_state_name(const Elevator *e)
{
    if (e->state == EV_IDLE) return "Idle";
    if (e->dir == DIR_UP)    return "Moving:Up";
    if (e->dir == DIR_DOWN)  return "Moving:Down";
    return "Moving";
}
