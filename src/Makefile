CC       ?= gcc
BASECFLAGS = -std=c11 -Wall -Wextra -Werror=implicit-function-declaration
CFLAGS   ?= $(BASECFLAGS) -O2 -MMD -MP
CPPFLAGS ?= -I.
LDLIBS   ?= -lcheck -lsubunit -lm -lpthread -lrt

SRC       := $(filter-out tests/%,$(wildcard *.c))
OBJ       := $(SRC:.c=.o)
DEPS      := $(OBJ:.o=.d)

TEST_SRC  := $(wildcard tests/*.c)
TEST_OBJ  := $(TEST_SRC:.c=.o)
TEST_DEPS := $(TEST_OBJ:.o=.d)
DEPS      += $(TEST_DEPS)            

LIB := s21_decimal.a
BIN := tests_runner

COV_FLAGS   = --coverage -O0 -g
COV_DIR     = coverage
COV_HTML    = $(COV_DIR)/index.html

.PHONY: all
all: $(LIB)

$(LIB): $(OBJ)
	@echo "  AR    $@"
	@ar rcs $@ $^

%.o: %.c
	@echo "  CC    $<"
	@$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

tests/%.o: tests/%.c
	@echo "  CC    $<"
	@$(CC) $(CFLAGS) $(CPPFLAGS) -c $< -o $@

.PHONY: test
test: $(LIB) $(TEST_OBJ)
	@echo "  LINK  $(BIN)"
	@$(CC) $(CFLAGS) $(CPPFLAGS) -o $(BIN) $(TEST_OBJ) $(LIB) $(LDLIBS)
	@./$(BIN)

.PHONY: gcov_report
gcov_report: clean
	@echo "  COV   build with coverage"
	@$(MAKE) --no-print-directory CFLAGS="$(BASECFLAGS) $(COV_FLAGS) -MMD -MP" $(LIB)
	@$(MAKE) --no-print-directory CFLAGS="$(BASECFLAGS) $(COV_FLAGS) -MMD -MP" $(BIN)
	@./$(BIN)
	@echo "  COV   gcovr html -> $(COV_DIR)"
	@mkdir -p $(COV_DIR)
	@gcovr -r . --html --html-details -o $(COV_HTML)
	@echo "  DONE  report: $(COV_HTML)"

$(BIN): $(LIB) $(TEST_OBJ)
	@echo "  LINK  $(BIN)"
	@$(CC) $(CFLAGS) $(CPPFLAGS) -o $(BIN) $(TEST_OBJ) $(LIB) $(LDLIBS)

.PHONY: clean distclean
clean:
	@echo "  CLEAN"
	@rm -f $(OBJ) $(TEST_OBJ) $(DEPS)
	@rm -f $(BIN) $(LIB)
	@rm -f *.o tests/*.o
	@rm -f *.gcno *.gcda tests/*.gcno tests/*.gcda
	@rm -f *.gcov
	@rm -rf $(COV_DIR)


distclean: clean
	@rm -f $(LIB)

-include $(DEPS)
