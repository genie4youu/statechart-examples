# 04 — watchdog (heartbeat 타임아웃)

감시 대상은 살아 있는 동안 주기적으로 heartbeat(kick)를 보낸다. 워치독은 마지막 kick 이후 흐른 시간을 세다가, 정해진 시간 안에 다음 kick이 오지 않으면 Fault로 넘어간다. 상대가 멈췄거나 응답을 못 하는 상황을 잡아내는 안전 패턴이다.

Stateflow라면 Transition에 `after(TIMEOUT, tick)` 을 다는 패턴을, 여기서는 tick을 세는 카운터로 옮겼다.

---

## State 설계

```
             kick               after(TIMEOUT) 동안 kick 없음
  Idle ------------> Monitoring --------------------------------> Fault
   ^                  |     ^                                       |
   |                  | kick| (카운터 리셋)                          |
   |                  +-----+                                       |
   +---------------------- reset --------------------------------- +
```

| State | 뜻 |
| --- | --- |
| `Idle` | 아직 감시 시작 전. 첫 kick을 기다린다 |
| `Monitoring` | 감시 중. 매 tick 카운터를 올리고, kick이 오면 0으로 리셋 |
| `Fault` | 타임아웃. reset을 받기 전까지 머문다 |

두 가지 설계 결정이 있다.

- **Fault는 kick으로 안 풀린다.** 한번 타임아웃이 나면 스스로 회복하지 않고 명시적인 reset을 받아야 한다. 안전 로직에서는 결함을 조용히 넘기지 않고 붙잡아 두는 편이 낫다.
- **reset이 kick보다 우선이다.** 한 tick에 둘 다 오면 Fault를 빠져나가는 것을 먼저 처리한다.

---

## 실행

```bash
make        # 빌드 + 테스트
make clean
```

필요한 것은 `gcc` 와 `make` 뿐이다.

---

## 실제 출력

kick을 몇 번 보내다가 끊고, Fault가 난 뒤 kick과 reset을 차례로 넣어보는 시나리오다. (`WATCHDOG_TIMEOUT = 5`)

```
 tick | kick | reset | state      | fault | expect
------+------+-------+------------+-------+-----------
   0  |  Y  |   .   | Monitoring |   no  | Monitoring
   1  |  Y  |   .   | Monitoring |   no  | Monitoring
   2  |  Y  |   .   | Monitoring |   no  | Monitoring
   3  |  .  |   .   | Monitoring |   no  | Monitoring   <- kick 끊김 elapsed=1
   4  |  .  |   .   | Monitoring |   no  | Monitoring   <- elapsed=2
   5  |  .  |   .   | Monitoring |   no  | Monitoring   <- elapsed=3
   6  |  .  |   .   | Monitoring |   no  | Monitoring   <- elapsed=4
   7  |  .  |   .   | Fault      |  YES  | Fault        <- elapsed=5, Fault
   8  |  Y  |   .   | Fault      |  YES  | Fault        <- kick 만으론 안 풀림
   9  |  .  |   .   | Fault      |  YES  | Fault
  10  |  .  |   Y   | Idle       |   no  | Idle         <- reset 으로 복귀
  11  |  .  |   .   | Idle       |   no  | Idle
  12  |  Y  |   .   | Monitoring |   no  | Monitoring   <- 다시 감시

 [PASS] 모든 tick 이 기대 State 와 일치한다.
```

tick 3에서 kick이 끊기고, 정확히 5 tick 뒤인 tick 7에서 Fault로 넘어간다. tick 8에서 kick을 줘도 Fault는 유지되고, tick 10의 reset에서만 Idle로 복귀한다.

---

## 테스트가 확인하는 것

- kick이 규칙적으로 오는 동안은 Fault로 가지 않는다.
- kick이 끊기면 정확히 TIMEOUT tick 뒤에 Fault로 간다 (더 빠르지도 늦지도 않게).
- Fault는 kick만으로는 안 풀리고, reset을 받아야 풀린다.

각 tick의 기대 State를 시나리오에 함께 적어 넣고, 실제 State와 하나씩 비교한다.

---

## 파일 구조

```
04-watchdog/
├─ src/
│  ├─ watchdog.h    State 정의, 인터페이스
│  └─ watchdog.c    3-State FSM 구현
├─ test/
│  └─ test_watchdog.c  kick/reset 시나리오와 기대 State 비교
└─ Makefile
```

---

## TIMEOUT 을 얼마로 둘 것인가

`WATCHDOG_TIMEOUT` 은 감시 대상의 정상 kick 주기보다 넉넉히 커야 한다. 너무 촘촘하면 잠깐의 지터에도 헛 Fault가 나고, 너무 느슨하면 진짜 멈춤을 늦게 잡는다. kick 주기와 허용 지터를 알면 정할 수 있다.

---

## 참고

- [Fault Detection Control Logic — MathWorks](https://www.mathworks.com/help/stateflow/ug/detecting-changes-in-data-values.html)
- [Temporal Logic — MathWorks](https://www.mathworks.com/help/stateflow/ug/using-temporal-logic-in-state-actions-and-transitions.html)
