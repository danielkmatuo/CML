#target executables
TEST_LINALG := test_linalg
TEST_PROB := test_probability

#tests dir
TEST_LINALG_DIR := ./tests/linalg
TEST_PROB_DIR := ./tests/probability

#srcs dir
LINALG_DIR := ./src/linalg
PROB_DIR := ./src/probability

#target dir
BUILD_DIR := ./build

#tests files
TEST_LINALG_SRCS := $(shell find $(TEST_LINALG_DIR) -name '*.c')
TEST_PROB_SRCS := $(shell find $(TEST_PROB_DIR) -name '*.c')

#src files
LINALG_SRCS := $(shell find $(LINALG_DIR) -name '*.c')
PROB_SRCS := $(shell find $(PROB_DIR) -name '*.c')

#compiler variables
CC := clang
CPPFLAGS := -Iinclude
CFLAGS := -Wall -Wextra -std=c17 -O0 -fsanitize=address,undefined
LIBFLAGS := -lm

.PHONY: linalg
linalg: $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(LIBFLAGS) $(LINALG_SRCS) $(TEST_LINALG_SRCS) -o $(BUILD_DIR)/$(TEST_LINALG)

.PHONY: probability
probability: $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(LIBFLAGS) $(LINALG_SRCS) $(PROB_SRCS) $(TEST_PROB_SRCS) -o $(BUILD_DIR)/$(TEST_PROB)

$(BUILD_DIR):
	mkdir $(BUILD_DIR)

#clean the build
.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)
