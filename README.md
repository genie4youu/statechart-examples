# stateflow-examples

[![tests](https://github.com/genie4youu/stateflow-examples/actions/workflows/ci.yml/badge.svg)](https://github.com/genie4youu/stateflow-examples/actions/workflows/ci.yml)

> Stateflow를 공부하면서 나온 개념을 **돌아가는 C 코드와 테스트**로 확인하는 예제 모음.
> 각 예제는 블로그 글 하나와 짝을 이루고, 글에서 한 주장을 테스트가 통과/실패로 증명한다.

블로그 → **[제어 소프트웨어 노트](https://genie4youu.github.io)**

---

## 왜 만드는가

Stateflow의 실행 순서에는 직관과 어긋나는 지점이 몇 군데 있다.

- 병렬(AND) State는 "동시"에 실행되지 않는다
- Condition Action은 Transition이 실패해도 이미 실행된 뒤다
- `during` 은 상시 실행되지 않는다

이런 건 글로 읽으면 고개를 끄덕이지만 손이 기억하지 못한다. 그래서 가장 작은 C 코드로 재현하고 테스트로 못 박는다.

> 각 예제는 `make` 한 번으로 빌드되고 테스트가 통과해야 한다. 안 돌아가는 코드는 올리지 않는다.

---

## 예제 목록

| # | 예제 | 다루는 것 | 짝이 되는 글 | 상태 |
| --- | --- | --- | --- | --- |
| 01 | **[`01-traffic-light`](01-traffic-light/)** | State, Transition, 시간 기반 전이 | | 완료 |
| 02 | **[`02-elevator`](02-elevator/)** | 계층 State (Moving 안에 Up / Down) | | 완료 |
| 03 | **[`03-debounce`](03-debounce/)** | 노이즈 신호 안정화 (4-State FSM) | | 완료 |
| 04 | **[`04-watchdog`](04-watchdog/)** | heartbeat 타임아웃 → Fault | | 완료 |
| 05 | **[`05-parallel-race`](05-parallel-race/)** | 병렬 State의 공유 Data 경합, 1 스텝 지연 | [병렬(AND) State는 "동시"에 실행되지 않는다](https://genie4youu.github.io/posts/stateflow-parallel-and-is-not-simultaneous/) | 완료 |

---

## 05-parallel-race

로직이 완전히 같아도, 병렬 State의 실행 순서 하나 때문에 결과가 한 스텝 늦는다.

`chart_order_ok.c` 와 `chart_order_bad.c` 를 나란히 열어보면 다른 건 두 줄의 순서뿐이다.

```c
/* ok */                          /* bad */
c->temp = adc_reading;            c->fan  = (c->temp > 30.0f);
c->fan  = (c->temp > 30.0f);      c->temp = adc_reading;
```

테스트가 두 구현에 같은 입력을 먹이고 지연을 측정한다.

```
순서 A (ok)   측정된 지연: 0 스텝   [PASS]
순서 B (bad)  측정된 지연: 1 스텝   [PASS]
```

→ **[자세히](05-parallel-race/)**

---

## 실행

각 예제 폴더에서:

```bash
make        # 빌드 + 테스트
make clean
```

필요한 것은 `gcc` 와 `make` 뿐이다. 외부 의존성은 없다.

---

## 도구에 대해

예제는 순수 C로 작성한다. Stateflow나 특정 툴이 없어도 누구나 `make` 로 돌려볼 수 있게 하기 위해서다.

앞으로 그래픽 모델링과 코드 생성이 필요한 예제는 [QM (Quantum Leaps)](https://www.state-machine.com/products/qm)을 함께 쓸 예정이다. 무료로 쓸 수 있고 production 품질의 C 코드를 생성한다.

---

## 참고

- [Stateflow Documentation — MathWorks](https://www.mathworks.com/help/stateflow/)
- [MAB Modeling Guidelines — MathWorks](https://www.mathworks.com/help/simulink/mab-modeling-guidelines.html)
