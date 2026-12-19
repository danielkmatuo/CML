#target executables
TEST_LINALG := test_linalg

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

#compiler variables
CC := clang
CPPFLAGS := -Iinclude
CFLAGS := -Wall -Wextra -std=c17 -O0 -fsanitize=address,undefined
LIBFLAGS := -lm

.PHONY: linalg
linalg: $(BUILD_DIR)
	$(CC) $(CFLAGS) $(CPPFLAGS) $(LIBFLAGS) $(LINALG_SRCS) $(TEST_LINALG_SRCS) -o $(BUILD_DIR)/$(TEST_LINALG)

$(BUILD_DIR):
	mkdir $(BUILD_DIR)

#clean the build
.PHONY: clean
clean:
	rm -rf $(BUILD_DIR)
