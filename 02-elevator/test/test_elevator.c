/*
 * test_elevator.c
 *
 * 계층 State 엘리베이터가 이렇게 도는지 확인한다.
 *   - Idle 에서 요청을 받으면 방향을 정해 Moving 으로 (올바른 자식 State)
 *   - 목표 쪽으로 한 층씩 이동
 *   - 도착하면 Moving 에서 Idle 로 (자식이 Up 이든 Down 이든)
 *
 * 3층에서 시작해 7층 요청(위로), 도착 후 2층 요청(아래로)을 넣는다.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "elevator.h"

typedef struct {
    int         request;      /* 이 tick 에 넣을 요청 (0 = 없음) */
    int         exp_floor;    /* step 후 기대 층 */
    const char *exp_state;    /* step 후 기대 State */
} Step;

static const Step STEPS[] = {
    /* req, 층, State */
    { 7, 4, "Moving:Up"   },  /* 3->요청7, 한 층 올라 4 */
    { 0, 5, "Moving:Up"   },
    { 0, 6, "Moving:Up"   },
    { 0, 7, "Idle"        },  /* 7 도착 -> Idle */
    { 2, 6, "Moving:Down" },  /* 요청2, 한 층 내려 6 */
    { 0, 5, "Moving:Down" },
    { 0, 4, "Moving:Down" },
    { 0, 3, "Moving:Down" },
    { 0, 2, "Idle"        },  /* 2 도착 -> Idle */
    { 0, 2, "Idle"        },  /* 요청 없으면 그대로 */
};
#define N (int)(sizeof(STEPS) / sizeof(STEPS[0]))

int main(void)
{
    Elevator e;
    elevator_init(&e, 3);

    printf("\n");
    printf("=====================================================\n");
    printf(" elevator FSM (계층 State: Moving 안에 Up / Down)\n");
    printf("=====================================================\n\n");
    printf(" 시작: %d 층, %s\n\n", 3, elevator_state_name(&e));
    printf(" step | req | floor | state       | expect\n");
    printf("------+-----+-------+-------------+-------------\n");

    int fails = 0;
    for (int i = 0; i < N; i++) {
        if (STEPS[i].request != 0) {
            elevator_request(&e, STEPS[i].request);
        }
        elevator_step(&e);

        const char *got = elevator_state_name(&e);
        int bad = (e.current != STEPS[i].exp_floor) ||
                  (strcmp(got, STEPS[i].exp_state) != 0);
        if (bad) fails++;

        char req[8];
        if (STEPS[i].request) snprintf(req, sizeof req, "%d", STEPS[i].request);
        else                  snprintf(req, sizeof req, ".");

        printf("  %2d  |  %-2s | %3d   | %-11s | %d %s%s\n",
               i, req, e.current, got,
               STEPS[i].exp_floor, STEPS[i].exp_state,
               bad ? "  <-- FAIL" : "");
    }

    printf("\n");
    if (fails != 0) {
        printf(" [FAIL] %d 개 step 이 기대와 다르다.\n\n", fails);
        return EXIT_FAILURE;
    }

    printf(" [PASS] 올라갈 때도 내려갈 때도, 도착하면 Moving 에서 Idle 로 돌아왔다.\n");
    printf("        도착 처리는 자식(Up/Down)마다가 아니라 바깥(Moving)에 한 번만 있다.\n\n");
    return EXIT_SUCCESS;
}
