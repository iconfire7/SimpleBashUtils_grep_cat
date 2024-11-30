СС = gcc
ERRFL = -Wall -Werror -Wextra

all: s21_grep

s21_grep: main.o parser.o execution.o
	$(CC) $(ERRFL) main.o parser.o exclution.o -o s21_grep

parser.o:
	$(CC) $(ERRFL) -c parser.c -o parser.o
 
main.o:
	$(CC) $(ERRFL) -c main.c -o main.o

execution.o:
	$(CC) $(ERRFL) -c exclution.c -o exclution.o

clean:
	rm -rf *.o s21_grep

test:
	bash test.sh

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