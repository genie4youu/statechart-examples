/*
 * debounce.h — 노이즈 신호를 안정화하는 debounce FSM
 *
 * 버튼이나 스위치의 raw 입력은 눌리는 순간 0과 1 사이를 여러 번 튄다(bounce).
 * 이 튐을 그대로 읽으면 한 번 누른 걸 여러 번 눌린 것으로 오인한다.
 *
 * debounce 는 "입력이 새 값을 N 샘플 연속 유지해야 출력을 바꾼다"는 규칙으로
 * 튐을 걸러낸다. Stateflow 라면 `duration` 연산자로 표현할 패턴을,
 * 여기서는 4-State FSM 으로 옮겼다.
 *
 *        [in==1]              N 샘플 유지
 *   Low ---------> WaitHigh -------------> High
 *    ^   <---------            <-------------  |
 *    |    [in==0] (튐, 리셋)      [in==1](튐)   | [in==0]
 *    |                                          v
 *    +----------------- WaitLow <---------------+
 *              N 샘플 유지
 *
 * 출력은 안정된 값만 낸다:
 *   Low, WaitHigh   -> 출력 0   (아직 High 로 확정 안 됨)
 *   High, WaitLow   -> 출력 1   (아직 Low 로 확정 안 됨)
 */
#ifndef DEBOUNCE_H
#define DEBOUNCE_H

#include <stdbool.h>

/* 출력이 바뀌려면 새 값이 이만큼 연속으로 들어와야 한다 */
#define DEBOUNCE_N 3

typedef enum {
    DB_LOW,        /* 안정: 출력 0 */
    DB_WAIT_HIGH,  /* 1 을 봤다, 확정 대기 */
    DB_HIGH,       /* 안정: 출력 1 */
    DB_WAIT_LOW    /* 0 을 봤다, 확정 대기 */
} DebounceState;

typedef struct {
    DebounceState state;
    int           count;   /* 새 값이 연속으로 유지된 샘플 수 */
} Debounce;

/* 초기 상태(Low, 출력 0)로 되돌린다 */
void debounce_init(Debounce *d);

/* raw 입력 한 샘플을 넣고 한 스텝 실행한다 */
void debounce_step(Debounce *d, bool raw);

/* 현재 debounce 된 안정 출력 (Low/WaitHigh=0, High/WaitLow=1) */
bool debounce_output(const Debounce *d);

/* 현재 State 이름 (로그/디버그용) */
const char *debounce_state_name(const Debounce *d);

#endif /* DEBOUNCE_H */
