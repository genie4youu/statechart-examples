# 03 — debounce (노이즈 신호 안정화)

버튼이나 스위치의 raw 입력은 눌리는 순간 0과 1 사이를 여러 번 튄다. 이 튐을 그대로 읽으면 한 번 누른 것이 여러 번으로 읽힌다. debounce는 새 값이 N 샘플 연속 유지돼야 출력을 바꾸는 규칙으로 튐을 걸러낸다.

Stateflow라면 `duration` 연산자로 표현할 패턴을, 여기서는 4-State FSM으로 옮겼다.

---

## State 설계

```
       [in==1]              N 샘플 연속 유지
  Low ---------> WaitHigh -------------------> High
   ^   <---------            <-------------------  |
   |    [in==0] 튐, 리셋        [in==1] 튐, 리셋      | [in==0]
   |                                                 v
   +------------------- WaitLow <--------------------+
                N 샘플 연속 유지
```

출력은 안정된 값만 낸다.

| State | 출력 | 뜻 |
| --- | --- | --- |
| `Low` | 0 | 안정적으로 0 |
| `WaitHigh` | 0 | 1을 봤지만 아직 확정 전 |
| `High` | 1 | 안정적으로 1 |
| `WaitLow` | 1 | 0을 봤지만 아직 확정 전 |

`WaitHigh` 에서 0이 들어오면(튐) 카운트를 버리고 `Low` 로 돌아간다. N 샘플 연속으로 1이 유지돼야만 `High` 로 확정된다. 뗄 때도 대칭이다.

---

## 실행

```bash
make        # 빌드 + 테스트
make clean
```

필요한 것은 `gcc` 와 `make` 뿐이다.

---

## 실제 출력

노이즈 낀 버튼 입력 시퀀스를 넣는다. 눌림 직후 `1,0,1` 글리치, 뗌 직후 `0,1` 글리치가 섞여 있다. (`DEBOUNCE_N = 3`)

```
 step | raw | state      | out | expect
------+-----+------------+-----+-------
   0  |  0  | Low        |  0  |   0
   1  |  0  | Low        |  0  |   0
   2  |  1  | WaitHigh   |  0  |   0
   3  |  0  | Low        |  0  |   0     <- 글리치 무시
   4  |  1  | WaitHigh   |  0  |   0
   5  |  1  | WaitHigh   |  0  |   0
   6  |  1  | High       |  1  |   1     <- 3 연속, 출력 전환
   7  |  1  | High       |  1  |   1
   8  |  1  | High       |  1  |   1
   9  |  1  | High       |  1  |   1
  10  |  0  | WaitLow    |  1  |   1
  11  |  1  | High       |  1  |   1     <- 글리치 무시
  12  |  0  | WaitLow    |  1  |   1
  13  |  0  | WaitLow    |  1  |   1
  14  |  0  | Low        |  0  |   0     <- 3 연속, 출력 전환
  15  |  0  | Low        |  0  |   0

 [PASS] 모든 스텝이 기대와 일치한다.
```

step 2와 3에서 raw는 `1 → 0` 으로 튀지만 출력은 0을 유지한다. step 4~6에서 1이 세 번 연속되고 나서야 출력이 1로 바뀐다. 뗄 때(step 10~14)도 같은 방식으로 `0,1` 글리치를 무시한다.

---

## 테스트가 확인하는 것

이 테스트는 두 가지를 단언한다.

- 짧은 글리치(N 미만 유지)는 출력을 바꾸지 못한다.
- 새 값이 N 샘플 연속 유지되면 출력이 바뀐다.

기대 출력을 손으로 미리 계산해 배열로 넣고, 매 스텝 실제 출력과 하나씩 비교한다. 하나라도 어긋나면 그 스텝을 표시하고 실패로 끝난다.

---

## 파일 구조

```
03-debounce/
├─ src/
│  ├─ debounce.h    State 정의, 인터페이스
│  └─ debounce.c    4-State FSM 구현
├─ test/
│  └─ test_debounce.c  노이즈 시퀀스를 넣고 기대 출력과 비교
└─ Makefile
```

---

## N 을 얼마로 둘 것인가

`DEBOUNCE_N` 은 튐이 지속되는 시간과 응답 지연 사이의 트레이드오프다.

- 너무 작으면 튐을 다 못 거른다.
- 너무 크면 실제 입력에 대한 반응이 그만큼 늦는다.

샘플 주기와 스위치의 최대 bounce 시간을 알면 정할 수 있다. 예를 들어 샘플 주기가 1ms이고 bounce가 최대 5ms까지 간다면, N은 그보다 커야 한다.

---

## 참고

- [Debounce Signals — MathWorks](https://www.mathworks.com/help/stateflow/ug/debounce-signals.html)
- [Detect Changes in Data and Expression Values — MathWorks](https://www.mathworks.com/help/stateflow/ug/detecting-changes-in-data-values.html)
