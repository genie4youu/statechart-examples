/*
 * chart_order_ok.c
 *
 * 실행 순서:  TempSensor(1)  ->  FanControl(2)
 *             ^^^^^^^^^^^^^      ^^^^^^^^^^^^
 *             쓰는 쪽이 먼저      읽는 쪽이 나중
 *
 * 공유 변수 `temp` 를 쓰는 상태가 먼저 실행되므로,
 * 읽는 상태는 "이번 스텝에 갱신된 값" 을 본다.  -> 지연 없음
 */
#include "chart.h"

void chart_init(Chart *c, float initial_temp)
{
    c->temp = initial_temp;
    c->fan  = (initial_temp > FAN_ON_THRESHOLD);
}

void chart_step(Chart *c, float adc_reading)
{
    /* ── 병렬 상태 1: TempSensor ──────────────────────────
       during: temp = read_adc();                          */
    c->temp = adc_reading;

    /* ── 병렬 상태 2: FanControl ──────────────────────────
       during: fan = (temp > 30);
       바로 위에서 갱신한 temp 를 읽는다.                   */
    c->fan = (c->temp > FAN_ON_THRESHOLD);
}

const char *chart_order_name(void)
{
    return "TempSensor(1) -> FanControl(2)  [write-then-read]";
}
