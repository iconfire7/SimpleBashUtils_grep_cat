СС = gcc
ERRFL = -Wall -Werror -Wextra

all: s21_cat

s21_cat: main.o parser.o execution.o
	$(CC) $(ERRFL) main.o parser.o exclution.o -o s21_cat

parser.o:
	$(CC) $(ERRFL) -c parser.c -o parser.o
 
main.o:
	$(CC) $(ERRFL) -c main.c -o main.o

execution.o:
	$(CC) $(ERRFL) -c exclution.c -o exclution.o

clean:
	rm -rf *.o s21_cat

test:
	 bash cat_test_single_leaks.sh

clang-format-do:
	cp ../../materials/linters/.clang-format .
	clang-format -i *.c *.h
	rm -rf .clang-format

clang-format-chek:
	cp ../../materials/linters/.clang-format .
	clang-format -n *.c *.h
	rm -rf .clang-format

rebuild:
	make clean
	make all