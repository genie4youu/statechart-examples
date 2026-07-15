# 03-debounce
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

$(BUILD)/test_debounce: test/test_debounce.c src/debounce.c src/debounce.h | $(BUILD)
	$(CC) $(CFLAGS) -o $@ test/test_debounce.c src/debounce.c

test: $(BUILD)/test_debounce
	@./$(BUILD)/test_debounce

clean:
	@rm -rf $(BUILD)
