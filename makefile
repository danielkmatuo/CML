#target executables
LINALG_TEST := test_linalg

#tests dir
TEST_LINALG_DIR := ./tests/linalg

#srcs dir
LINALG_DIR := ./src/linalg

#target dir
BUILD_DIR := ./build

#tests files
TEST_LINALG_SRCS := $(shell find $(TEST_LINALG_DIR) -name '*.c')

#src files
LINALG_SRCS := $(shell find $(LINALG_DIR) -name '*.c')

#objects
LINALG_OBJS := (LINALG_SRCS:%=$(BUILD_DIR)/%.o)

#compiler variables
CC := clang
CPPFLAGS := -Iinclude
CFLAGS := -Wall -Wextra -std=c17 -O0 -fsanitize=address,undefined

.PHONY: vector
vector:
	$(CC) $(CFLAGS) $(CPPFLAGS)

#clean the build
.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)
