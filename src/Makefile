CC = gcc
CFLAGS = -Wall -Wextra -Werror -Wno-stringop-overflow -std=c11
GCOV_FLAGS = --coverage
CHECK_LIBS = -lcheck -lm -lpthread

ifeq ($(shell uname), Linux)
	CHECK_LIBS += -lsubunit -lrt
endif
-Wno-stringop-overflow
# Исходные файлы
SRC = s21_string.c s21_sprintf.c s21_special_func.c
OBJ = $(SRC:.c=.o)

.PHONY: all clean test gcov_report rebuild

all: s21_string.a

# Создание статической библиотеки
s21_string.a: $(OBJ)
	ar rcs s21_string.a $(OBJ)
	ranlib s21_string.a

# Компиляция объектных файлов
%.o: %.c s21_string.h s21_error.h
	$(CC) $(CFLAGS) -c $< -o $@

test: s21_string.a
	$(CC) $(CFLAGS) -c s21_test.c -o s21_test.o
	$(CC) s21_test.o s21_string.a $(CHECK_LIBS) -o s21_test
	./s21_test

# Отчет о покрытии кода
gcov_report: clean
	$(CC) $(CFLAGS) $(GCOV_FLAGS) $(SRC) s21_test.c $(CHECK_LIBS) -o s21_test
	./s21_test
	lcov -t "s21_string" -o coverage.info -c -d .
	genhtml -o report coverage.info

clean:
	rm -rf *.o *.a *.gcno *.gcda *.gcov s21_test coverage.info report

rebuild: clean all