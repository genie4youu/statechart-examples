/*
 * test_traffic.c
 *
 * 신호등이 정해진 시간표대로 도는지 확인한다.
 *   Green 은 GREEN_TICKS 동안,
 *   Yellow 는 YELLOW_TICKS 동안,
 *   Red 는 RED_TICKS 동안 유지되고 다시 Green 으로 돌아온다.
 *
 * 한 사이클 = 3 + 1 + 2 = 6 tick. 두 사이클을 돌려
 * 매 tick 의 State 를 기대 순서와 비교한다.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "traffic.h"

/* init 직후(tick 처리 전)가 Green, 그 뒤 매 step 후의 State 를 나열.
   GREEN_TICKS=3 이면 step 1,2 후에도 Green, step 3 후 Yellow 로 바뀐다. */
static const char *EXPECT[] = {
    /* 사이클 1 */
    "Green", "Green", "Yellow",   /* step 1,2,3 */
    "Red",   "Red",   "Green",    /* step 4,5,6 */
    /* 사이클 2 (반복) */
    "Green", "Green", "Yellow",
    "Red",   "Red",   "Green",
};
#define N (int)(sizeof(EXPECT) / sizeof(EXPECT[0]))

int main(void)
{
    Traffic t;
    traffic_init(&t);

    printf("\n");
    printf("=================================================\n");
    printf(" traffic light FSM  (Green %d, Yellow %d, Red %d)\n",
           GREEN_TICKS, YELLOW_TICKS, RED_TICKS);
    printf("=================================================\n\n");
    printf(" 초기: %s\n\n", traffic_state_name(&t));
    printf(" step | state  | expect | 비고\n");
    printf("------+--------+--------+---------------\n");

    int fails = 0;
    const char *prev = traffic_state_name(&t);
    for (int i = 0; i < N; i++) {
        traffic_step(&t);
        const char *got = traffic_state_name(&t);

        int mismatch = strcmp(got, EXPECT[i]) != 0;
        if (mismatch) fails++;

        const char *note = "";
        if (mismatch)                 note = "  <-- FAIL";
        else if (strcmp(got, prev))   note = "  <-- 전환";

        printf("  %2d  | %-6s | %-6s |%s\n", i + 1, got, EXPECT[i], note);
        prev = got;
    }

    printf("\n");
    if (fails != 0) {
        printf(" [FAIL] %d 개 step 이 기대 State 와 다르다.\n\n", fails);
        return EXIT_FAILURE;
    }

    printf(" [PASS] 두 사이클 모두 Green->Yellow->Red->Green 시간표대로 돌았다.\n\n");
    return EXIT_SUCCESS;
}
