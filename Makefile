CC ?= cc
CFLAGS ?= -O2 -g
CPPFLAGS ?=
LDFLAGS ?=
LDLIBS ?=
BUILD ?= build

STRICT = -std=c11 -Wall -Wextra -Werror
SANITIZERS = -fsanitize=address,undefined -fno-sanitize-recover=all
ifeq ($(shell uname -s),Linux)
# Avoid intermittent ASan startup failures with PIE on Linux.
ASAN_LDFLAGS = -no-pie
endif
LESSONS = pointers arrays layout lifetime ownership offsets free-list translation typed-arena
EXAMPLES = $(addprefix $(BUILD)/,$(LESSONS))

.PHONY: all test demo demos asan valgrind clean
all: $(BUILD)/heap-demo $(EXAMPLES) $(BUILD)/bounds

$(BUILD):
	mkdir -p $@

$(BUILD)/arena.o: src/arena.c include/arena.h Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) -Iinclude $(CFLAGS) $(STRICT) -c $< -o $@

$(BUILD)/heap-demo: src/heap_demo.c $(BUILD)/arena.o include/arena.h
	$(CC) $(CPPFLAGS) -Iinclude $(CFLAGS) $(STRICT) $(LDFLAGS) $< $(BUILD)/arena.o $(LDLIBS) -o $@

$(BUILD)/test-arena: tests/test_arena.c $(BUILD)/arena.o include/arena.h
	$(CC) $(CPPFLAGS) -Iinclude $(CFLAGS) $(STRICT) $(LDFLAGS) $< $(BUILD)/arena.o $(LDLIBS) -o $@

$(EXAMPLES): $(BUILD)/%: examples/%.c $(BUILD)/arena.o include/arena.h
	$(CC) $(CPPFLAGS) -Iinclude $(CFLAGS) $(STRICT) $(LDFLAGS) $< $(BUILD)/arena.o $(LDLIBS) -o $@

$(BUILD)/bounds: examples/bounds.c Makefile | $(BUILD)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(STRICT) $(LDFLAGS) $< $(LDLIBS) -o $@

test: $(BUILD)/test-arena
	./$(BUILD)/test-arena

demo: $(BUILD)/heap-demo
	./$(BUILD)/heap-demo

demos: $(EXAMPLES) $(BUILD)/bounds
	@set -e; for example in $(EXAMPLES) $(BUILD)/bounds; do \
	    printf '\n== %s ==\n' "$$example"; "./$$example"; \
	done

asan:
	$(MAKE) BUILD=build/asan CFLAGS="-O1 -g -fno-omit-frame-pointer $(SANITIZERS)" LDFLAGS="$(LDFLAGS) $(ASAN_LDFLAGS)" test demo demos

valgrind: $(BUILD)/test-arena
	valgrind --leak-check=full --show-leak-kinds=all --errors-for-leak-kinds=all --error-exitcode=1 ./$(BUILD)/test-arena

clean:
	rm -rf build
