# 02-elevator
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

$(BUILD)/test_elevator: test/test_elevator.c src/elevator.c src/elevator.h | $(BUILD)
	$(CC) $(CFLAGS) -o $@ test/test_elevator.c src/elevator.c

test: $(BUILD)/test_elevator
	@./$(BUILD)/test_elevator

clean:
	@rm -rf $(BUILD)
