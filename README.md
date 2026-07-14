# statechart-examples

[![tests](https://github.com/genie4youu/statechart-examples/actions/workflows/ci.yml/badge.svg)](https://github.com/genie4youu/statechart-examples/actions/workflows/ci.yml)

> 상태기계(statechart)의 개념을 **돌아가는 코드와 테스트**로 확인하는 예제 모음.
> 각 예제는 블로그 글 하나와 짝을 이루고, **글의 주장을 테스트가 증명한다.**

📝 블로그 → **[상태기계 노트](https://genie4youu.github.io)**

---

## 왜 만드는가

Stateflow(그리고 Harel statechart 일반)의 실행 의미론에는 **직관과 어긋나는 지점**이 몇 군데 있다.

- 병렬(AND) 상태는 "동시"가 아니다
- `{조건 동작}` 은 천이가 실패해도 이미 실행된 뒤다
- `during` 은 상시 실행되지 않는다

이런 건 **글로 읽으면 고개를 끄덕이지만 손이 기억하지 못한다.**
그래서 **가장 작은 C 코드로 재현하고, 테스트로 못 박는다.**

> 📌 **원칙:** 각 예제는 `make` 한 번으로 빌드되고 테스트가 통과해야 한다.
> 안 돌아가는 코드는 예제가 아니다.

---

## 예제 목록

| # | 예제 | 보여주는 것 | 짝이 되는 글 | 상태 |
| --- | --- | --- | --- | --- |
| 01 | `01-traffic-light` | state · transition · 시간 연산자 | | 🚧 예정 |
| 02 | `02-elevator` | 계층 상태 (hierarchy) | | 🚧 예정 |
| 03 | `03-debounce` | `duration` · 노이즈 안정화 | | 🚧 예정 |
| 04 | `04-watchdog` | `after()` 타임아웃 · fault | | 🚧 예정 |
| **05** | **[`05-parallel-race`](05-parallel-race/)** | **병렬 상태의 공유 변수 경합 → 1 스텝 지연** | [병렬(AND) 상태는 "동시"가 아니다](https://genie4youu.github.io/posts/stateflow-parallel-and-is-not-simultaneous/) | ✅ **완료** |

---

## 05-parallel-race — 지금 볼 것

**로직이 완전히 같아도, 병렬 상태의 실행 순서 하나 때문에 결과가 한 스텝 늦는다.**

`chart_order_ok.c` 와 `chart_order_bad.c` 를 나란히 열어보면 **다른 건 두 줄의 순서뿐**이다.

```c
/* ok */                          /* bad */
c->temp = adc_reading;            c->fan  = (c->temp > 30.0f);
c->fan  = (c->temp > 30.0f);      c->temp = adc_reading;
```

테스트가 두 구현에 같은 입력을 먹이고 **지연을 측정한다.**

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

필요한 것: `gcc`, `make`. 외부 의존성 없음.

---

## 도구에 대해

예제는 **순수 C**로 작성한다. Stateflow나 특정 툴이 없어도 누구나 돌려볼 수 있게 하기 위해서다.

statechart의 개념은 **[Harel의 statechart(1987)](https://www.sciencedirect.com/science/article/pii/0167642387900359)** 에서 왔고, Stateflow는 그것을 구현한 여러 도구 중 하나다. 개념이 본질이고 도구는 그 다음이다.

앞으로 그래픽 모델링과 코드 생성이 필요한 예제는 **[QM (Quantum Leaps)](https://www.state-machine.com/products/qm)** — 무료로 쓸 수 있고 production C 코드를 생성하는 statechart 도구 — 를 함께 사용할 예정이다.

---

## 참고

- [Stateflow Documentation — MathWorks](https://www.mathworks.com/help/stateflow/)
- [MAB Modeling Guidelines — MathWorks](https://www.mathworks.com/help/simulink/mab-modeling-guidelines.html)
