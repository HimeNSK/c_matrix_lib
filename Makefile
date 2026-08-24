UNAME_S := $(shell uname -s)

CC = gcc
CFLAGS = -Wall -Werror -Wextra -g
IFLAGS = -I.

SRC_DIR = src
TEST_DIR = tests
LIB = c_matrix.a

SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(SRC:.c=.o)

TEST_SRC = 	$(TEST_DIR)/test_main.c \
			$(TEST_DIR)/test_create_remove.c \
			$(TEST_DIR)/test_eq.c \
			$(TEST_DIR)/test_arithmetic.c \
			$(TEST_DIR)/test_transform.c \
			$(TEST_DIR)/test_calc.c

ifeq ($(UNAME_S),Darwin)
	LEAKS_CMD = leaks -atExit -- ./test_run
else
	LEAKS_CMD = valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./test_run
endif

all:
	@rm -f $(OBJ) $(LIB)
	$(MAKE) $(LIB)
	@echo "Build complete: $(LIB)"

%.o: %.c
	$(CC) $(CFLAGS) $(IFLAGS) -c $< -o $@

$(LIB): $(OBJ)
	ar rcs $@ $^
	@echo "Library $(LIB) created."

test:
	@rm -f $(OBJ) $(LIB) test_run
	$(MAKE) $(LIB)
	@echo "=== Compiling tests ==="
	gcc $(CFLAGS) $(IFLAGS) -o test_run $(TEST_SRC) $(LIB) -lcheck -lsubunit -pthread -lm
	@echo "=== Running tests ==="
	./test_run

leaks: test
	@echo "=== Running memory leak check ==="
	$(LEAKS_CMD)

gcov_report: CFLAGS += -fprofile-arcs -ftest-coverage
gcov_report: clean $(LIB)
	@echo "=== Compiling tests with coverage ==="
	gcc $(CFLAGS) $(IFLAGS) -o test_run $(TEST_SRC) $(LIB) -lcheck -lsubunit -pthread -lm
	@echo "=== Running tests ==="
	./test_run
	@echo "=== Generating Gcov Report ==="
	lcov --capture --directory . --output-file coverage.info
	genhtml coverage.info --output-directory gcov_report
	@echo "Report generated in ./gcov_report/index.html"

cppcheck:
	@echo "Running cppcheck..."
	cppcheck --enable=all \
	--suppress=missingIncludeSystem \
	--suppress=unusedFunction \
	--suppress=duplicateCondition \
	--suppress=knownConditionTrueFalse \
	$(SRC_DIR)

clangn:
	@echo "Checking code format..."
	clang-format -n --Werror $(SRC_DIR)/*.c *.h

clangi:
	@echo "Applying code format..."
	clang-format -i $(SRC_DIR)/*.c *.h

clean:
	rm -rf $(SRC_DIR)/*.o $(SRC_DIR)/*.gcda $(SRC_DIR)/*.gcno *.gcov *.a *.info test_run gcov_report

.PHONY: all clean test gcov_report cppcheck clang-format-check clang-format leaks