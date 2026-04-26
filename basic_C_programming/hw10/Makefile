CFLAGS = -g -Wall -Wshadow 
GCC = gcc $(CFLAGS)
LIBS = -lm
SRCS = main.c hw10.c
TARGET = hw10
OBJS = $(SRCS:%.c=%.o)
VALGRIND = valgrind --leak-check=full --tool=memcheck --verbose --log-file

$(TARGET): $(OBJS)
	$(GCC) $(OBJS) -o $@ $(LIBS)

.c.o: 
	$(GCC) -c $*.c 

testall: test1 test2 test3 test4 test5 test6 test17 test18 test19 test20

test1: $(TARGET)
	./hw10 inputs/test1.bmp > outputs/output1.txt
	diff outputs/output1.txt expected/expected1.txt

test2: $(TARGET)
	./hw10 inputs/test2.bmp > outputs/output2.txt
	diff outputs/output2.txt expected/expected2.txt

test3: $(TARGET)
	./hw10 inputs/test3.bmp > outputs/output3.txt
	diff outputs/output3.txt expected/expected3.txt

test4: $(TARGET)
	./hw10 inputs/test4.bmp > outputs/output4.txt
	diff outputs/output4.txt expected/expected4.txt

test5: $(TARGET)
	./hw10 inputs/test5.bmp > outputs/output5.txt
	diff outputs/output5.txt expected/expected5.txt

test6: $(TARGET)
	./hw10 inputs/test6.bmp > outputs/output6.txt
	diff outputs/output6.txt expected/expected6.txt

test17: $(TARGET)
	-./hw10 inputs/test17.bmp > outputs/output17.txt
	diff -w -B outputs/output17.txt expected/expected17.txt

test18: $(TARGET)
	-./hw10 inputs/test18.bmp > outputs/output18.txt
	diff -w -B outputs/output18.txt expected/expected18.txt

test19: $(TARGET)
	-./hw10 inputs/test19.bmp > outputs/output19.txt
	diff -w -B outputs/output19.txt expected/expected19.txt

test20: $(TARGET)
	-./hw10 inputs/test20.bmp > outputs/output20.txt
	diff -w -B outputs/output20.txt expected/expected20.txt

testmem: $(TARGET)
	valgrind ./hw10 inputs/test1.bmp > outputs/output1.txt

clean:
	rm -f *.o a.out $(TARGET) *log
	rm -f -r outputs *~ 
	mkdir outputs

