# 01 — traffic light (시간 기반 State 전이)

가장 기본적인 예제다. State 세 개(Green, Yellow, Red)가 정해진 시간이 지나면 다음으로 넘어간다. State, Transition, 그리고 "시간이 지나면 전이"를 보여준다.

Stateflow라면 Transition에 `after(N, tick)` 을 다는 패턴을, 여기서는 State에 머문 tick 수를 세는 카운터로 옮겼다.

---

## State 설계

```
  Green --(3 tick)--> Yellow --(1 tick)--> Red
    ^                                        |
    +--------------- (2 tick) ---------------+
```

| State | 지속 tick | 다음 |
| --- | --- | --- |
| `Green` | 3 | Yellow |
| `Yellow` | 1 | Red |
| `Red` | 2 | Green |

한 사이클은 `3 + 1 + 2 = 6` tick이다.

---

## 실행

```bash
make        # 빌드 + 테스트
make clean
```

필요한 것은 `gcc` 와 `make` 뿐이다.

---

## 실제 출력

두 사이클을 돌린다.

```
 step | state  | expect | 비고
------+--------+--------+---------------
   1  | Green  | Green  |
   2  | Green  | Green  |
   3  | Yellow | Yellow |  <-- 전환
   4  | Red    | Red    |  <-- 전환
   5  | Red    | Red    |
   6  | Green  | Green  |  <-- 전환
   7  | Green  | Green  |
   8  | Green  | Green  |
   9  | Yellow | Yellow |  <-- 전환
  10  | Red    | Red    |  <-- 전환
  11  | Red    | Red    |
  12  | Green  | Green  |  <-- 전환

 [PASS] 두 사이클 모두 Green->Yellow->Red->Green 시간표대로 돌았다.
```

Green이 세 tick(step 1~3), Yellow가 한 tick, Red가 두 tick 유지되고 다시 Green으로 돌아온다. 두 번째 사이클도 같은 시간표를 반복한다.

---

## 테스트가 확인하는 것

각 State가 정해진 tick 수만큼만 유지되고 정해진 순서로 순환하는지, 두 사이클에 걸쳐 매 step의 State를 기대 순서와 비교한다.

---

## 파일 구조

```
01-traffic-light/
├─ src/
│  ├─ traffic.h    State 정의, 인터페이스
│  └─ traffic.c    3-State FSM 구현
├─ test/
│  └─ test_traffic.c  두 사이클을 돌리고 기대 순서와 비교
└─ Makefile
```

---

## 참고

- [Represent Operating Modes by Using States — MathWorks](https://www.mathworks.com/help/stateflow/ug/states.html)
- [Temporal Logic — MathWorks](https://www.mathworks.com/help/stateflow/ug/using-temporal-logic-in-state-actions-and-transitions.html)
