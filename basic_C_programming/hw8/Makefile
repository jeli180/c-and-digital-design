CC = gcc
TARGET = ./hw08

CFLAGS = -std=c99 -Wall -Wshadow -Werror -Wvla -g -pedantic -fstack-protector-strong --param ssp-buffer-size=1
OFLAGS = -std=c99 -Wall -Wshadow -Werror -Wvla -O3 -pedantic -fstack-protector-strong --param ssp-buffer-size=1

SRCS = $(wildcard ./*.c)
OBJS = $(patsubst ./%.c, ./%.o, $(SRCS))

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $^

./%.o: ./%.c
	$(CC) $(CFLAGS) -c -o $@ $<

clean:
	rm -f ./*.o $(TARGET) ./*.txt

.PHONY: all clean
