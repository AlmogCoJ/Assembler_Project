assembler: src/Main.o src/passes/Pre_assembler.o src/passes/First_pass.o src/passes/Second_pass.o \
	src/encoding/instructions_f.o src/encoding/instructions_f_f.o src/encoding/kidud.o src/helpers/line_parser.o \
	src/helpers/symbol_table.o src/helpers/data_image.o src/passes/Secondp_f.o \
	src/passes/Second_pass_ido_helper.o src/helpers/OUTPUTS.o
	gcc -ansi -Wall -pedantic src/Main.o src/passes/Pre_assembler.o src/passes/First_pass.o src/passes/Second_pass.o src/encoding/instructions_f.o src/encoding/instructions_f_f.o src/encoding/kidud.o src/helpers/line_parser.o src/helpers/symbol_table.o src/helpers/data_image.o src/passes/Secondp_f.o src/passes/Second_pass_ido_helper.o src/helpers/OUTPUTS.o -o assembler

src/Main.o: src/Main.c src/passes/Pre_assembler.h src/passes/First_pass.h src/passes/Second_pass.h
	gcc -c -ansi -Wall -pedantic -Isrc/passes -Isrc/encoding -Isrc/helpers src/Main.c -o src/Main.o

src/passes/Pre_assembler.o: src/passes/Pre_assembler.c src/passes/Pre_assembler.h
	gcc -c -ansi -Wall -pedantic -Isrc/passes -Isrc/encoding -Isrc/helpers src/passes/Pre_assembler.c -o src/passes/Pre_assembler.o

src/passes/First_pass.o: src/passes/First_pass.c src/passes/First_pass.h src/passes/Pre_assembler.h \
	src/encoding/instructions_f.h src/encoding/instructions_f_f.h src/encoding/kidud.h \
	src/helpers/line_parser.h src/helpers/symbol_table.h src/helpers/data_image.h
	gcc -c -ansi -Wall -pedantic -Isrc/passes -Isrc/encoding -Isrc/helpers src/passes/First_pass.c -o src/passes/First_pass.o

src/passes/Second_pass.o: src/passes/Second_pass.c src/passes/Second_pass.h src/passes/First_pass.h \
	src/encoding/instructions_f.h src/encoding/instructions_f_f.h src/encoding/kidud.h \
	src/helpers/line_parser.h src/helpers/symbol_table.h src/passes/Secondp_f.h \
	src/passes/Second_pass_ido_helper.h src/helpers/OUTPUTS.h
	gcc -c -ansi -Wall -pedantic -Isrc/passes -Isrc/encoding -Isrc/helpers src/passes/Second_pass.c -o src/passes/Second_pass.o

src/encoding/instructions_f.o: src/encoding/instructions_f.c src/encoding/instructions_f.h src/helpers/symbol_table.h
	gcc -c -ansi -Wall -pedantic -Isrc/passes -Isrc/encoding -Isrc/helpers src/encoding/instructions_f.c -o src/encoding/instructions_f.o

src/encoding/instructions_f_f.o: src/encoding/instructions_f_f.c src/encoding/instructions_f_f.h src/encoding/instructions_f.h src/helpers/symbol_table.h
	gcc -c -ansi -Wall -pedantic -Isrc/passes -Isrc/encoding -Isrc/helpers src/encoding/instructions_f_f.c -o src/encoding/instructions_f_f.o

src/encoding/kidud.o: src/encoding/kidud.c src/encoding/kidud.h src/encoding/instructions_f.h src/encoding/instructions_f_f.h
	gcc -c -ansi -Wall -pedantic -Isrc/passes -Isrc/encoding -Isrc/helpers src/encoding/kidud.c -o src/encoding/kidud.o

src/helpers/line_parser.o: src/helpers/line_parser.c src/helpers/line_parser.h src/helpers/symbol_table.h
	gcc -c -ansi -Wall -pedantic -Isrc/passes -Isrc/encoding -Isrc/helpers src/helpers/line_parser.c -o src/helpers/line_parser.o

src/helpers/symbol_table.o: src/helpers/symbol_table.c src/helpers/symbol_table.h src/helpers/line_parser.h
	gcc -c -ansi -Wall -pedantic -Isrc/passes -Isrc/encoding -Isrc/helpers src/helpers/symbol_table.c -o src/helpers/symbol_table.o

src/helpers/data_image.o: src/helpers/data_image.c src/helpers/data_image.h src/helpers/line_parser.h src/helpers/symbol_table.h
	gcc -c -ansi -Wall -pedantic -Isrc/passes -Isrc/encoding -Isrc/helpers src/helpers/data_image.c -o src/helpers/data_image.o

src/passes/Secondp_f.o: src/passes/Secondp_f.c src/passes/Secondp_f.h src/helpers/symbol_table.h
	gcc -c -ansi -Wall -pedantic -Isrc/passes -Isrc/encoding -Isrc/helpers src/passes/Secondp_f.c -o src/passes/Secondp_f.o

src/passes/Second_pass_ido_helper.o: src/passes/Second_pass_ido_helper.c src/passes/Second_pass_ido_helper.h src/helpers/symbol_table.h src/helpers/line_parser.h
	gcc -c -ansi -Wall -pedantic -Isrc/passes -Isrc/encoding -Isrc/helpers src/passes/Second_pass_ido_helper.c -o src/passes/Second_pass_ido_helper.o

src/helpers/OUTPUTS.o: src/helpers/OUTPUTS.c src/helpers/OUTPUTS.h src/passes/First_pass.h src/passes/Secondp_f.h src/helpers/symbol_table.h src/helpers/data_image.h
	gcc -c -ansi -Wall -pedantic -Isrc/passes -Isrc/encoding -Isrc/helpers src/helpers/OUTPUTS.c -o src/helpers/OUTPUTS.o

clean:
	rm -f src/Main.o src/passes/Pre_assembler.o src/passes/First_pass.o src/passes/Second_pass.o src/encoding/instructions_f.o src/encoding/instructions_f_f.o src/encoding/kidud.o src/helpers/line_parser.o src/helpers/symbol_table.o src/helpers/data_image.o src/passes/Secondp_f.o src/passes/Second_pass_ido_helper.o src/helpers/OUTPUTS.o assembler

