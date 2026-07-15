/*
 * test_watchdog.c
 *
 * 워치독이 세 가지를 지키는지 확인한다.
 *   (1) 규칙적으로 kick 이 오는 동안은 Fault 로 가지 않는다.
 *   (2) kick 이 끊기면 정확히 TIMEOUT tick 뒤에 Fault 로 간다.
 *   (3) Fault 는 kick 만으로는 안 풀리고, reset 을 받아야 풀린다.
 *
 * 한 시나리오를 tick 시퀀스로 만들어 넣고, 각 tick 의 상태를
 * 미리 계산한 기대값과 비교한다.
 */
#include <stdio.h>
#include <stdlib.h>
#include "watchdog.h"

typedef struct {
    bool        kick;
    bool        reset;
    const char *expect_state;  /* 이 tick 을 처리한 뒤 기대 State */
    const char *note;
} Step;

/*
 * TIMEOUT = 5 기준 시나리오.
 *
 * 1) kick 을 몇 번 규칙적으로 보낸다 (Monitoring 유지, Fault 없음)
 * 2) kick 을 끊는다. elapsed 가 1..5 로 오르고 5 에서 Fault
 * 3) Fault 에서 kick 을 보내도 안 풀린다
 * 4) reset 을 보내면 Idle 로 복귀
 */
static const Step STEPS[] = {
    /* kick, reset, 기대 State,   설명 */
    { true,  false, "Monitoring", "첫 kick, 감시 시작" },
    { true,  false, "Monitoring", "" },
    { true,  false, "Monitoring", "" },

    { false, false, "Monitoring", "kick 끊김 elapsed=1" },
    { false, false, "Monitoring", "elapsed=2" },
    { false, false, "Monitoring", "elapsed=3" },
    { false, false, "Monitoring", "elapsed=4" },
    { false, false, "Fault",      "elapsed=5 -> Fault" },

    { true,  false, "Fault",      "Fault 에서 kick 만으론 안 풀림" },
    { false, false, "Fault",      "여전히 Fault" },

    { false, true,  "Idle",       "reset -> Idle 복귀" },
    { false, false, "Idle",       "첫 kick 대기" },
    { true,  false, "Monitoring", "다시 kick, 감시 재개" },
};
#define N (int)(sizeof(STEPS) / sizeof(STEPS[0]))

int main(void)
{
    Watchdog w;
    watchdog_init(&w);

    printf("\n");
    printf("=========================================================\n");
    printf(" watchdog FSM  (kick 없이 %d tick 지나면 Fault)\n", WATCHDOG_TIMEOUT);
    printf("=========================================================\n\n");
    printf(" tick | kick | reset | state      | fault | expect\n");
    printf("------+------+-------+------------+-------+-----------\n");

    int fails = 0;
    for (int i = 0; i < N; i++) {
        watchdog_step(&w, STEPS[i].kick, STEPS[i].reset);

        const char *got = watchdog_state_name(&w);
        int mismatch = 0;
        /* 문자열 비교 */
        {
            const char *a = got, *b = STEPS[i].expect_state;
            while (*a && *b && *a == *b) { a++; b++; }
            mismatch = (*a != *b);
        }
        if (mismatch) fails++;

        printf("  %2d  |  %s  |   %s   | %-10s |  %s  | %-10s%s\n",
               i,
               STEPS[i].kick  ? "Y" : ".",
               STEPS[i].reset ? "Y" : ".",
               got,
               watchdog_is_fault(&w) ? "YES" : " no",
               STEPS[i].expect_state,
               mismatch ? "  <-- FAIL" : "");
        if (STEPS[i].note[0] != '\0' && !mismatch) {
            /* 설명은 통과 시에만, 줄을 덜 어지럽게 */
        }
    }

    printf("\n");
    if (fails != 0) {
        printf(" [FAIL] %d 개 tick 이 기대 State 와 다르다.\n\n", fails);
        return EXIT_FAILURE;
    }

    printf(" [PASS] 모든 tick 이 기대 State 와 일치한다.\n");
    printf("        - kick 이 오는 동안 Fault 없음\n");
    printf("        - kick 끊긴 뒤 정확히 %d tick 에 Fault\n", WATCHDOG_TIMEOUT);
    printf("        - Fault 는 kick 이 아니라 reset 으로만 해제됨\n\n");
    return EXIT_SUCCESS;
}
