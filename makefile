CC = gcc
CFLAGS = -ansi -Wall -pedantic

# test_fp is a temporary target, used only while the first pass is being
# built. the final target of the project will be the assembler itself,
# built from assembler.c and the modules below.

test_fp: first_pass.o symbol_table.o test_first_pass.o
	$(CC) $(CFLAGS) first_pass.o symbol_table.o test_first_pass.o -o test_fp

first_pass.o: first_pass.c first_pass.h symbol_table.h
	$(CC) $(CFLAGS) -c first_pass.c

symbol_table.o: symbol_table.c symbol_table.h
	$(CC) $(CFLAGS) -c symbol_table.c

test_first_pass.o: test_first_pass.c first_pass.h symbol_table.h
	$(CC) $(CFLAGS) -c test_first_pass.c

clean:
	rm -f *.o test_fp
