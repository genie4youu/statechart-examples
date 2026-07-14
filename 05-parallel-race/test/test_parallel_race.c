/*
 * test_parallel_race.c
 *
 * 병렬(AND) 상태의 실행 순서가 만드는 "1 스텝 지연" 을 측정한다.
 *
 * 방법
 * ----
 * 온도가 임계값(30도)을 넘어서는 입력 시퀀스를 준비하고,
 * 두 구현(순서 정상 / 순서 뒤집힘)에 똑같이 먹인다.
 *
 *   - 입력이 처음 30도를 넘는 스텝  = trigger_step
 *   - 팬이 처음 켜지는 스텝          = fan_on_step
 *   - 지연(lag) = fan_on_step - trigger_step
 *
 * 기대값
 * ------
 *   TempSensor(1) -> FanControl(2)   lag = 0   (쓰고 나서 읽는다)
 *   FanControl(1) -> TempSensor(2)   lag = 1   (읽고 나서 쓴다)
 *
 * 이 테스트는 "버그를 잡는" 테스트가 아니라 "차이를 증명하는" 테스트다.
 * 두 경우 모두 PASS 해야 한다. 그래야 지연이 실재함이 증명된다.
 *
 * 빌드 시 -DEXPECTED_LAG=<0|1> 로 기대 지연을 주입한다.
 */
#include <stdio.h>
#include <stdlib.h>
#include "chart.h"

#ifndef EXPECTED_LAG
#error "EXPECTED_LAG must be defined (0 for ok order, 1 for bad order)"
#endif

#define NSTEPS 8

/* 25도에서 35도로 급변하는 입력. 임계값 30도를 스텝 3에서 넘는다. */
static const float INPUT[NSTEPS] = {
    25.0f, 25.0f, 25.0f, 35.0f, 35.0f, 35.0f, 25.0f, 25.0f
};

static int first_index_above(const float *v, int n, float th)
{
    for (int i = 0; i < n; i++) {
        if (v[i] > th) return i;
    }
    return -1;
}

int main(void)
{
    Chart c;
    int fan_on_step = -1;

    printf("\n");
    printf("=====================================================================\n");
    printf(" 병렬(AND) 상태 실행 순서 -> 1 스텝 지연 측정\n");
    printf(" 실행 순서 : %s\n", chart_order_name());
    printf(" 임계값    : %.1f 도\n", (double)FAN_ON_THRESHOLD);
    printf("=====================================================================\n");
    printf("\n");
    printf(" step | ADC 입력 | chart.temp | fan | 비고\n");
    printf("------+----------+------------+-----+---------------------------\n");

    chart_init(&c, INPUT[0]);

    for (int k = 0; k < NSTEPS; k++) {
        chart_step(&c, INPUT[k]);

        if (c.fan && fan_on_step < 0) {
            fan_on_step = k;
        }

        const char *note = "";
        if (INPUT[k] > FAN_ON_THRESHOLD && !c.fan) {
            note = "<-- 온도는 넘었는데 팬이 꺼져 있다";
        } else if (k == fan_on_step) {
            note = "<-- 팬 ON";
        }

        printf("  %2d  |   %5.1f  |    %5.1f   | %3s | %s\n",
               k, (double)INPUT[k], (double)c.temp,
               c.fan ? "ON" : "off", note);
    }

    int trigger_step = first_index_above(INPUT, NSTEPS, FAN_ON_THRESHOLD);
    int lag = (fan_on_step >= 0 && trigger_step >= 0)
              ? (fan_on_step - trigger_step) : -999;

    printf("\n");
    printf(" 입력이 임계값을 처음 넘은 스텝 : %d\n", trigger_step);
    printf(" 팬이 처음 켜진 스텝            : %d\n", fan_on_step);
    printf(" -----------------------------------\n");
    printf(" 측정된 지연(lag)               : %d 스텝\n", lag);
    printf(" 기대한 지연(EXPECTED_LAG)      : %d 스텝\n", EXPECTED_LAG);
    printf("\n");

    if (lag != EXPECTED_LAG) {
        printf(" [FAIL] 지연이 기대값과 다르다.\n\n");
        return EXIT_FAILURE;
    }

    printf(" [PASS] 지연이 기대값과 일치한다.\n");
    if (EXPECTED_LAG == 0) {
        printf("        쓰는 상태를 먼저 실행하면 같은 스텝에 즉시 반영된다.\n\n");
    } else {
        printf("        읽는 상태를 먼저 실행하면 지난 스텝의 값을 읽는다.\n");
        printf("        => 로직은 같지만 '순서' 하나 때문에 한 스텝 늦는다.\n\n");
    }
    return EXIT_SUCCESS;
}
