OBJ := $(patsubst %.c,%.o,$(wildcard *.c))

rbt: $(OBJ)
	gcc -o $@ $^

clean:
	rm -f *.o rbt