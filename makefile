CC = gcc
CFLAGS = -ansi -Wall -pedantic

# test_driver is a temporary target, used while the modules are being built.
# the final target of the project will be the assembler itself, built from
# assembler.c together with the modules below.

test_driver: first_pass.o line_parser.o data_image.o symbol_table.o test_driver.o
	$(CC) $(CFLAGS) first_pass.o line_parser.o data_image.o symbol_table.o test_driver.o -o test_driver

first_pass.o: first_pass.c first_pass.h line_parser.h data_image.h symbol_table.h
	$(CC) $(CFLAGS) -c first_pass.c

line_parser.o: line_parser.c line_parser.h symbol_table.h
	$(CC) $(CFLAGS) -c line_parser.c

data_image.o: data_image.c data_image.h line_parser.h symbol_table.h
	$(CC) $(CFLAGS) -c data_image.c

symbol_table.o: symbol_table.c symbol_table.h
	$(CC) $(CFLAGS) -c symbol_table.c

test_driver.o: test_driver.c first_pass.h data_image.h symbol_table.h
	$(CC) $(CFLAGS) -c test_driver.c

clean:
	rm -f *.o test_driver test_fp
