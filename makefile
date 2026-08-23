assembler: Main.o Pre_assembler.o First_pass.o Second_pass.o \
	instructions_f.o instructions_f_f.o kidud.o line_parser.o \
	symbol_table.o data_image.o Secondp_f.o \
	Second_pass_ido_helper.o OUTPUTS.o
	gcc -ansi -Wall -pedantic Main.o Pre_assembler.o First_pass.o Second_pass.o instructions_f.o instructions_f_f.o kidud.o line_parser.o symbol_table.o data_image.o Secondp_f.o Second_pass_ido_helper.o OUTPUTS.o -o assembler

Main.o: Main.c Pre_assembler.h First_pass.h Second_pass.h
	gcc -c -ansi -Wall -pedantic Main.c -o Main.o

Pre_assembler.o: Pre_assembler.c Pre_assembler.h
	gcc -c -ansi -Wall -pedantic Pre_assembler.c -o Pre_assembler.o

First_pass.o: First_pass.c First_pass.h Pre_assembler.h \
	instructions_f.h instructions_f_f.h kidud.h \
	line_parser.h symbol_table.h data_image.h
	gcc -c -ansi -Wall -pedantic First_pass.c -o First_pass.o

Second_pass.o: Second_pass.c Second_pass.h First_pass.h \
	instructions_f.h instructions_f_f.h kidud.h \
	line_parser.h symbol_table.h Secondp_f.h \
	Second_pass_ido_helper.h OUTPUTS.h
	gcc -c -ansi -Wall -pedantic Second_pass.c -o Second_pass.o

instructions_f.o: instructions_f.c instructions_f.h symbol_table.h
	gcc -c -ansi -Wall -pedantic instructions_f.c -o instructions_f.o

instructions_f_f.o: instructions_f_f.c instructions_f_f.h instructions_f.h symbol_table.h
	gcc -c -ansi -Wall -pedantic instructions_f_f.c -o instructions_f_f.o

kidud.o: kidud.c kidud.h instructions_f.h instructions_f_f.h
	gcc -c -ansi -Wall -pedantic kidud.c -o kidud.o

line_parser.o: line_parser.c line_parser.h symbol_table.h
	gcc -c -ansi -Wall -pedantic line_parser.c -o line_parser.o

symbol_table.o: symbol_table.c symbol_table.h line_parser.h
	gcc -c -ansi -Wall -pedantic symbol_table.c -o symbol_table.o

data_image.o: data_image.c data_image.h line_parser.h symbol_table.h
	gcc -c -ansi -Wall -pedantic data_image.c -o data_image.o

Secondp_f.o: Secondp_f.c Secondp_f.h symbol_table.h
	gcc -c -ansi -Wall -pedantic Secondp_f.c -o Secondp_f.o

Second_pass_ido_helper.o: Second_pass_ido_helper.c Second_pass_ido_helper.h symbol_table.h line_parser.h
	gcc -c -ansi -Wall -pedantic Second_pass_ido_helper.c -o Second_pass_ido_helper.o

OUTPUTS.o: OUTPUTS.c OUTPUTS.h First_pass.h Secondp_f.h symbol_table.h data_image.h
	gcc -c -ansi -Wall -pedantic OUTPUTS.c -o OUTPUTS.o

clean:
	rm -f Main.o Pre_assembler.o First_pass.o Second_pass.o instructions_f.o instructions_f_f.o kidud.o line_parser.o symbol_table.o data_image.o Secondp_f.o Second_pass_ido_helper.o OUTPUTS.o assembler
