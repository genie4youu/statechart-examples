# 02 — elevator (계층 State)

계층(hierarchy)을 보여주는 예제다. 바깥 State는 `Idle` 과 `Moving` 둘인데, `Moving` 안에 자식 State `GoingUp` 과 `GoingDown` 이 들어 있다.

---

## State 설계

```
        요청(target != current)              도착(current == target)
  Idle -----------------------> Moving ------------------------------> Idle
                                  |
                                  +-- GoingUp    (target > current)
                                  +-- GoingDown  (target < current)
```

| State | 자식 | 뜻 |
| --- | --- | --- |
| `Idle` | | 멈춰서 요청을 기다린다 |
| `Moving` | `GoingUp`, `GoingDown` | 목표 층으로 한 층씩 이동 |

---

## 계층이 절약하는 것

핵심은 도착 처리를 어디에 두느냐다.

"이동 중 목표 층에 도착하면 `Idle` 로 돌아간다"는 규칙은 올라가든 내려가든 똑같다. 계층이 있으면 이 Transition을 바깥(`Moving`)에 **한 번만** 그리면 `GoingUp` / `GoingDown` 어느 자식에 있든 적용된다.

계층이 없다면 `GoingUp -> Idle`, `GoingDown -> Idle` 을 **자식마다** 그려야 한다. 방향이 늘어날수록 반복도 늘어난다. 계층은 이 반복을 없앤다.

---

## 실행

```bash
make        # 빌드 + 테스트
make clean
```

필요한 것은 `gcc` 와 `make` 뿐이다.

---

## 실제 출력

3층에서 시작해 7층을 요청(위로)하고, 도착한 뒤 2층을 요청(아래로)한다.

```
 step | req | floor | state       | expect
------+-----+-------+-------------+-------------
   0  |  7  |   4   | Moving:Up   | 4 Moving:Up
   1  |  .  |   5   | Moving:Up   | 5 Moving:Up
   2  |  .  |   6   | Moving:Up   | 6 Moving:Up
   3  |  .  |   7   | Idle        | 7 Idle        <- 도착, Moving -> Idle
   4  |  2  |   6   | Moving:Down | 6 Moving:Down
   5  |  .  |   5   | Moving:Down | 5 Moving:Down
   6  |  .  |   4   | Moving:Down | 4 Moving:Down
   7  |  .  |   3   | Moving:Down | 3 Moving:Down
   8  |  .  |   2   | Idle        | 2 Idle        <- 도착, Moving -> Idle
   9  |  .  |   2   | Idle        | 2 Idle

 [PASS] 올라갈 때도 내려갈 때도, 도착하면 Moving 에서 Idle 로 돌아왔다.
```

step 3(위로 이동의 끝)과 step 8(아래로 이동의 끝) 둘 다 `Moving` 에서 `Idle` 로 돌아온다. 이 도착 처리 코드는 자식마다가 아니라 `Moving` 에 한 번만 있다.

---

## 테스트가 확인하는 것

- `Idle` 에서 요청을 받으면 방향에 맞는 자식 State로 진입한다 (`Moving:Up` 또는 `Moving:Down`).
- 목표 쪽으로 한 층씩 이동한다.
- 도착하면 자식이 Up이든 Down이든 `Idle` 로 돌아온다.

각 step의 층과 State를 기대값과 비교한다.

---

## 파일 구조

```
02-elevator/
├─ src/
│  ├─ elevator.h    State 정의, 인터페이스
│  └─ elevator.c    계층 State FSM 구현
├─ test/
│  └─ test_elevator.c  올라갔다 내려오는 시나리오와 기대값 비교
└─ Makefile
```

---

## 참고

- [State Hierarchy — MathWorks](https://www.mathworks.com/help/stateflow/ug/state-hierarchy.html)
- [Create Parent and Child Operating Modes — MathWorks](https://www.mathworks.com/help/stateflow/gs/get-started-hierarchy-chart.html)
