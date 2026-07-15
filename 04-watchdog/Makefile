# 04-watchdog
#
#   make        빌드 + 테스트 실행
#   make clean  정리

CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -Werror -O0 -g -Isrc
BUILD   := build

.PHONY: all test clean

all: test

$(BUILD):
	@mkdir -p $(BUILD)

$(BUILD)/test_watchdog: test/test_watchdog.c src/watchdog.c src/watchdog.h | $(BUILD)
	$(CC) $(CFLAGS) -o $@ test/test_watchdog.c src/watchdog.c

test: $(BUILD)/test_watchdog
	@./$(BUILD)/test_watchdog

clean:
	@rm -rf $(BUILD)
