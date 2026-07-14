# 05 — 병렬(AND) 상태의 공유 변수 경합

> **한 줄:** 로직이 완전히 같아도, 병렬 상태의 **실행 순서** 하나 때문에 결과가 한 스텝 늦는다.
> 이 예제는 그것을 **테스트로 측정해서 증명한다.**

관련 글 → [Stateflow의 병렬(AND) 상태는 "동시"에 실행되지 않는다](https://genie4youu.github.io/posts/stateflow-parallel-and-is-not-simultaneous/)

---

## 무엇을 보여주는가

Stateflow에서 병렬(AND) 상태는 **동시에 활성**이지만 **순차 실행**된다. 실행 순서는 각 상태의 우선순위 번호가 정하고, **기본값은 상태를 그린 순서**다.

두 병렬 상태가 변수 하나를 공유한다고 하자.

| 상태 | 하는 일 |
| --- | --- |
| `TempSensor` | `temp` 를 **쓴다** (write) |
| `FanControl` | `temp` 를 **읽어** 팬을 켠다 (read) |

```
순서 A:  TempSensor(1) → FanControl(2)     쓰고 나서 읽는다  ✅
순서 B:  FanControl(1) → TempSensor(2)     읽고 나서 쓴다    ⚠️
```

**순서 B에서는 읽는 쪽이 "지난 스텝의 값"을 본다.** 로직은 한 글자도 안 바꿨는데 한 스텝 늦는다.

---

## 실행

```bash
make        # 빌드 + 두 테스트 실행
make clean
```

필요한 것: `gcc`, `make`. 그 외 의존성 없음.

---

## 실제 출력

같은 입력 시퀀스(`25 → 25 → 25 → 35 → 35 → 35 → 25 → 25`)를 **두 구현에 똑같이** 먹인다.

### ✅ 순서 A — `TempSensor(1) → FanControl(2)`

```
 step | ADC 입력 | chart.temp | fan | 비고
------+----------+------------+-----+---------------------------
   0  |    25.0  |     25.0   | off |
   1  |    25.0  |     25.0   | off |
   2  |    25.0  |     25.0   | off |
   3  |    35.0  |     35.0   |  ON | <-- 팬 ON
   4  |    35.0  |     35.0   |  ON |
   5  |    35.0  |     35.0   |  ON |
   6  |    25.0  |     25.0   | off |
   7  |    25.0  |     25.0   | off |

 입력이 임계값을 처음 넘은 스텝 : 3
 팬이 처음 켜진 스텝            : 3
 측정된 지연(lag)               : 0 스텝

 [PASS] 쓰는 상태를 먼저 실행하면 같은 스텝에 즉시 반영된다.
```

### ⚠️ 순서 B — `FanControl(1) → TempSensor(2)`

```
 step | ADC 입력 | chart.temp | fan | 비고
------+----------+------------+-----+---------------------------
   0  |    25.0  |     25.0   | off |
   1  |    25.0  |     25.0   | off |
   2  |    25.0  |     25.0   | off |
   3  |    35.0  |     35.0   | off | <-- 온도는 넘었는데 팬이 꺼져 있다
   4  |    35.0  |     35.0   |  ON | <-- 팬 ON
   5  |    35.0  |     35.0   |  ON |
   6  |    25.0  |     25.0   |  ON |     <-- 온도는 내려갔는데 팬이 켜져 있다
   7  |    25.0  |     25.0   | off |

 입력이 임계값을 처음 넘은 스텝 : 3
 팬이 처음 켜진 스텝            : 4
 측정된 지연(lag)               : 1 스텝

 [PASS] 읽는 상태를 먼저 실행하면 지난 스텝의 값을 읽는다.
        => 로직은 같지만 '순서' 하나 때문에 한 스텝 늦는다.
```

---

## 코드를 돌려보고 알게 된 것

**지연이 대칭이다.** 글을 쓸 때는 "켜지는 게 늦는다"만 생각했는데, trace를 보니 **꺼지는 것도 늦는다.**

```
step 3 | 35.0도 | fan off   ← 켤 때가 됐는데 안 켜진다
step 6 | 25.0도 | fan ON    ← 끌 때가 됐는데 안 꺼진다
```

`FanControl` 은 **언제나 한 스텝 전의 세상**을 보고 판단한다. 온도가 오르든 내리든 마찬가지다.

안전 로직이라면 이게 치명적일 수 있다. 과열 감지가 한 스텝 늦고, 해제도 한 스텝 늦는다.

---

## 왜 이 테스트는 "실패하지 않는가"

이 테스트는 **버그를 잡는** 테스트가 아니라 **차이를 증명하는** 테스트다.

```c
/* Makefile 에서 주입 */
-DEXPECTED_LAG=0   // 순서 A
-DEXPECTED_LAG=1   // 순서 B
```

두 경우 모두 **PASS 해야 한다.** 순서 B의 지연이 정확히 1스텝임을 **측정하고 단언**함으로써, "실행 순서가 결과를 바꾼다"는 명제가 증명된다.

> 만약 어느 날 순서 B의 lag가 0으로 나온다면? 그건 툴체인이나 컴파일러가 **문장 순서를 재배치했다**는 뜻이고, 그 자체가 조사할 가치가 있는 사건이다. 테스트가 그걸 잡아준다.

---

## 파일 구조

```
05-parallel-race/
├─ src/
│  ├─ chart.h              공유 인터페이스 (Chart 구조체, chart_step)
│  ├─ chart_order_ok.c     TempSensor(1) → FanControl(2)
│  └─ chart_order_bad.c    FanControl(1) → TempSensor(2)   ← 두 줄의 순서만 다르다
├─ test/
│  └─ test_parallel_race.c 같은 입력을 두 구현에 먹이고 지연을 측정
└─ Makefile
```

`chart_order_ok.c` 와 `chart_order_bad.c` 를 **나란히 열어보라.** 다른 건 두 줄의 순서뿐이다.

---

## 설계 규칙 (배운 것)

| 상황 | 해법 |
| --- | --- |
| 하나가 **쓰고** 하나가 **읽는다** | **실행 순서**를 명시한다 (쓰는 쪽 먼저) |
| **여럿이 쓴다** | **순서로는 안 풀린다.** 설계를 바꿔 소유자를 하나로 좁힌다 |

두 번째는 [MAB 가이드라인 `jc_0722`](https://www.mathworks.com/help/simulink/mdl_gd/maab/jc_0722localdatadefinitioninparallelstates.html)가 말하는 바다 — *"한 병렬 상태 안에서만 쓰이는 로컬 변수는 그 상태 안에 정의되어야 한다."*

---

## 참고

- [Execution Order for Parallel States — MathWorks](https://www.mathworks.com/help/stateflow/ug/execution-order-for-parallel-states.html)
- [Control Parallel State Execution Order — MathWorks](https://www.mathworks.com/help/stateflow/ug/control-state-execution-order.html)
- [MAB Guideline `jc_0722`](https://www.mathworks.com/help/simulink/mdl_gd/maab/jc_0722localdatadefinitioninparallelstates.html)
