CC = gcc
TARGET = hw12

CFLAGS = -std=c99 -Wall -Wshadow -Werror -Wvla -g -pedantic -fstack-protector-strong --param ssp-buffer-size=1
OFLAGS = -std=c99 -Wall -Wshadow -Werror -Wvla -O3 -pedantic -fstack-protector-strong --param ssp-buffer-size=1

SRCS = $(wildcard ./*.c)
OBJS = $(patsubst ./%.c, ./%.o, $(SRCS))

all: $(TARGET)

testall: test1 test2 test3 test4
test1: hw12
	./hw12 data/1.txt 0 > 1_0.txt
	diff 1_0.txt expected/1_0.txt
test2: hw12
	./hw12 data/1.txt 1 > 1_1.txt
	diff 1_1.txt expected/1_1.txt
test3: hw12
	./hw12 data/2.txt 0 > 2_0.txt
	diff 2_0.txt expected/2_0.txt
test4: hw12
	./hw12 data/2.txt 1 > 2_1.txt
	diff 2_1.txt expected/2_1.txt

memory: mem1 mem2 mem3 mem4
mem1: hw12
	valgrind -s --leak-check=full --error-exitcode=135 ./hw12 data/1.txt 0
mem2: hw12
	valgrind -s --leak-check=full --error-exitcode=135 ./hw12 data/1.txt 1
mem3: hw12
	valgrind -s --leak-check=full --error-exitcode=135 ./hw12 data/2.txt 0
mem4: hw12
	valgrind -s --leak-check=full --error-exitcode=135 ./hw12 data/2.txt 1

$(TARGET): $(OBJS)
	$(CC) -o $@ $^ -lm

./%.o: ./%.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f ./*.o $(TARGET) ./*.txt output/*.txt

.PHONY: FORCE all testall memory clean