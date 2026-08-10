CC = gcc
CFLAGS = -ansi -Wall -pedantic

# test_driver is a temporary target, used while the modules are being built.
# the final target of the project will be the assembler itself, built from
# assembler.c together with the modules below.

test_driver: line_parser.o symbol_table.o test_driver.o
	$(CC) $(CFLAGS) line_parser.o symbol_table.o test_driver.o -o test_driver

line_parser.o: line_parser.c line_parser.h symbol_table.h
	$(CC) $(CFLAGS) -c line_parser.c

symbol_table.o: symbol_table.c symbol_table.h
	$(CC) $(CFLAGS) -c symbol_table.c

test_driver.o: test_driver.c line_parser.h symbol_table.h
	$(CC) $(CFLAGS) -c test_driver.c

clean:
	rm -f *.o test_driver
