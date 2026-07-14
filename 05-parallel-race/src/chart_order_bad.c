/*
 * chart_order_bad.c
 *
 * 실행 순서:  FanControl(1)  ->  TempSensor(2)
 *             ^^^^^^^^^^^^      ^^^^^^^^^^^^^
 *             읽는 쪽이 먼저     쓰는 쪽이 나중
 *
 * 공유 변수 `temp` 를 읽는 상태가 먼저 실행되므로,
 * 이번 스텝의 센서 값이 아직 반영되지 않았다.
 * -> 지난 스텝의 temp 를 읽는다  ->  1 스텝 지연
 *
 * ⚠️ 로직은 chart_order_ok.c 와 완전히 같다. 두 줄의 "순서" 만 다르다.
 *    Stateflow 에서는 상태를 그린 순서가 기본 실행 순서가 되므로,
 *    이 버그는 "마우스를 움직인 순서" 때문에 생길 수 있다.
 */
#include "chart.h"

void chart_init(Chart *c, float initial_temp)
{
    c->temp = initial_temp;
    c->fan  = (initial_temp > FAN_ON_THRESHOLD);
}

void chart_step(Chart *c, float adc_reading)
{
    /* ── 병렬 상태 1: FanControl ──────────────────────────
       during: fan = (temp > 30);
       이번 스텝의 adc_reading 은 아직 temp 에 반영되지 않았다.
       => 지난 스텝의 temp 를 읽는다.                       */
    c->fan = (c->temp > FAN_ON_THRESHOLD);

    /* ── 병렬 상태 2: TempSensor ──────────────────────────
       during: temp = read_adc();
       쓰는 건 그 다음이다. 이미 늦었다.                     */
    c->temp = adc_reading;
}

const char *chart_order_name(void)
{
    return "FanControl(1) -> TempSensor(2)  [read-then-write]";
}
