# 05-parallel-race
#
#   make        빌드 + 두 테스트 실행
#   make clean  정리
#
# 같은 테스트를 두 번 컴파일한다. 링크되는 chart 구현만 다르다.
#   - chart_order_ok.c   TempSensor(1) -> FanControl(2)   기대 지연 0
#   - chart_order_bad.c  FanControl(1) -> TempSensor(2)   기대 지연 1

CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Werror -O0 -g -Isrc
BUILD   := build

TEST_SRC := test/test_parallel_race.c

.PHONY: all test clean

all: test

$(BUILD):
	@mkdir -p $(BUILD)

$(BUILD)/test_ok: $(TEST_SRC) src/chart_order_ok.c src/chart.h | $(BUILD)
	$(CC) $(CFLAGS) -DEXPECTED_LAG=0 -o $@ $(TEST_SRC) src/chart_order_ok.c

$(BUILD)/test_bad: $(TEST_SRC) src/chart_order_bad.c src/chart.h | $(BUILD)
	$(CC) $(CFLAGS) -DEXPECTED_LAG=1 -o $@ $(TEST_SRC) src/chart_order_bad.c

test: $(BUILD)/test_ok $(BUILD)/test_bad
	@./$(BUILD)/test_ok
	@./$(BUILD)/test_bad
	@echo "====================================================================="
	@echo " 두 테스트 모두 PASS."
	@echo " => 로직이 같아도 병렬 상태의 실행 순서가 결과를 바꾼다는 것이 증명됐다."
	@echo "====================================================================="

clean:
	@rm -rf $(BUILD)
