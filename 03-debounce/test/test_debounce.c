/*
 * test_debounce.c
 *
 * debounce FSM 이 두 가지를 지키는지 확인한다.
 *   (1) 짧은 글리치(N 미만 유지)는 출력을 바꾸지 못한다.
 *   (2) 새 값이 N 샘플 연속 유지되면 출력이 바뀐다.
 *
 * 노이즈 낀 버튼 입력을 한 시퀀스로 만들어 넣고,
 * 각 스텝의 raw 입력과 debounce 출력을 나란히 출력한 뒤,
 * 미리 계산한 기대 출력과 하나씩 비교한다.
 */
#include <stdio.h>
#include <stdlib.h>
#include "debounce.h"

/*
 * raw 입력 시퀀스 (버튼을 누를 때 흔한 모양):
 *   - 초기 잠깐 0
 *   - 누르는 순간 튐: 1,0,1  (글리치, 각각 N=3 미만)
 *   - 확실히 눌림: 1,1,1,1,1   (N 연속 -> High 확정)
 *   - 떼는 순간 튐: 0,1        (글리치)
 *   - 확실히 뗌: 0,0,0,0       (N 연속 -> Low 확정)
 */
static const int RAW[] = {
    0, 0,
    1, 0, 1,             /* 눌림 튐 */
    1, 1, 1, 1, 1,       /* 눌림 확정 */
    0, 1,                /* 뗌 튐 */
    0, 0, 0, 0           /* 뗌 확정 */
};
#define N (int)(sizeof(RAW) / sizeof(RAW[0]))

/*
 * 손으로 따라간 기대 출력 (DEBOUNCE_N = 3):
 * idx raw state전이                      out
 *  0   0  Low                             0
 *  1   0  Low                             0
 *  2   1  WaitHigh(c1)                    0   <- 튐 시작, 아직 0
 *  3   0  Low (리셋)                       0   <- 글리치 무시
 *  4   1  WaitHigh(c1)                    0
 *  5   1  WaitHigh(c2)                    0
 *  6   1  WaitHigh(c3)->High              1   <- 3연속, 확정!
 *  7   1  High                            1
 *  8   1  High                            1
 *  9   1  High                            1
 * 10   0  WaitLow(c1)                     1   <- 뗌 시작, 아직 1
 * 11   1  High (리셋)                      1   <- 글리치 무시
 * 12   0  WaitLow(c1)                     1
 * 13   0  WaitLow(c2)                     1
 * 14   0  WaitLow(c3)->Low                0   <- 3연속, 확정!
 * 15   0  Low                             0
 */
static const int EXPECT[] = {
    0, 0,
    0, 0, 0,
    0, 1, 1, 1, 1,
    1, 1, 1, 1, 0,
    0
};

int main(void)
{
    Debounce d;
    debounce_init(&d);

    printf("\n");
    printf("======================================================\n");
    printf(" debounce FSM  (N = %d 샘플 연속이면 출력 확정)\n", DEBOUNCE_N);
    printf("======================================================\n\n");
    printf(" step | raw | state      | out | expect\n");
    printf("------+-----+------------+-----+-------\n");

    int fails = 0;
    for (int i = 0; i < N; i++) {
        debounce_step(&d, RAW[i] != 0);
        int out = debounce_output(&d) ? 1 : 0;

        const char *mark = "";
        if (out != EXPECT[i]) { mark = "  <-- FAIL"; fails++; }
        else if (i > 0 && EXPECT[i] != EXPECT[i - 1]) { mark = "  <-- 출력 전환"; }

        printf("  %2d  |  %d  | %-10s |  %d  |   %d%s\n",
               i, RAW[i], debounce_state_name(&d), out, EXPECT[i], mark);
    }

    printf("\n");
    if (fails != 0) {
        printf(" [FAIL] %d 개 스텝이 기대와 다르다.\n\n", fails);
        return EXIT_FAILURE;
    }

    printf(" [PASS] 모든 스텝이 기대와 일치한다.\n");
    printf("        - 눌림 직후 1,0,1 글리치는 무시됐다 (출력 0 유지)\n");
    printf("        - 3 연속 1 에서만 출력이 1 로 바뀌었다\n");
    printf("        - 뗌 직후 0,1 글리치도 무시됐다 (출력 1 유지)\n\n");
    return EXIT_SUCCESS;
}
