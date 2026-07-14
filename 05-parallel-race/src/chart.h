/*
 * chart.h — 병렬(AND) 상태의 공유 변수 경합 실증
 *
 * 두 개의 병렬 상태가 하나의 변수 `temp` 를 공유한다.
 *
 *   TempSensor : temp 를 쓴다  (write)
 *   FanControl : temp 를 읽는다 (read)
 *
 * Stateflow 에서 병렬(AND) 상태는 "동시에 활성" 이지만
 * "순차 실행" 된다. 실행 순서는 각 상태의 우선순위 번호가 정한다.
 *
 * 그래서 같은 로직인데 순서만 다른 두 구현을 만들 수 있다:
 *
 *   chart_order_ok.c   TempSensor(1) -> FanControl(2)   쓰고 나서 읽는다
 *   chart_order_bad.c  FanControl(1) -> TempSensor(2)   읽고 나서 쓴다  <- 1 스텝 지연
 *
 * 참고: https://www.mathworks.com/help/stateflow/ug/execution-order-for-parallel-states.html
 */
#ifndef CHART_H
#define CHART_H

#include <stdbool.h>

#define FAN_ON_THRESHOLD 30.0f

/* 차트의 데이터 (Stateflow 의 chart-local data 에 해당) */
typedef struct {
    float temp; /* 두 병렬 상태가 공유하는 변수 */
    bool  fan;  /* FanControl 의 출력 */
} Chart;

/* 차트를 초기 상태로 되돌린다 */
void chart_init(Chart *c, float initial_temp);

/*
 * 차트를 한 스텝 실행한다 (Stateflow 의 "wake up -> ... -> go to sleep").
 *
 * adc_reading : 이번 스텝에 센서가 읽은 값
 *
 * 이 함수의 구현이 두 개다. 링크되는 .c 파일에 따라
 * 병렬 상태의 실행 순서가 달라진다.
 */
void chart_step(Chart *c, float adc_reading);

/* 이 구현의 실행 순서를 사람이 읽을 수 있는 문자열로 */
const char *chart_order_name(void);

#endif /* CHART_H */
