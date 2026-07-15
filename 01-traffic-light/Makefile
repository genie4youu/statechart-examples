# 01-traffic-light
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

$(BUILD)/test_traffic: test/test_traffic.c src/traffic.c src/traffic.h | $(BUILD)
	$(CC) $(CFLAGS) -o $@ test/test_traffic.c src/traffic.c

test: $(BUILD)/test_traffic
	@./$(BUILD)/test_traffic

clean:
	@rm -rf $(BUILD)
