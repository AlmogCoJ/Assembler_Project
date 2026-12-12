# Assembler Project

This is our final project for the Systems Programming Laboratory course. We wrote it in C as a team of two: Almog and Ido.

The assembler reads `.as` files for the instruction set used in the course. It first expands macros, then runs two passes to process instructions, handle labels and create the output files.

## Files

- `src/Main.c` starts the program.
- `src/passes` contains the macro preprocessor, the two passes and their helper functions.
- `src/encoding` contains instruction handling and encoding.
- `src/helpers` contains the symbol table, line parser, data handling and output functions.
- `tests` contains the test files and saved output examples.

## Build and run

You need GCC and Make on Linux. From the project folder, run:

```bash
make
./assembler tests/file1.as
```

You can also pass several input files:

```bash
./assembler tests/file1.as tests/tesst.as
```

The output files are saved next to the input file:

- `.am` - source after macro expansion
- `.ob` - encoded instructions and data
- `.ent` and `.ext` - entry and external symbol information, when needed

To remove the compiled program and object files, run `make clean`.

## Tests

The `tests` folder contains input files and saved output examples. `file1.as` and `tesst.as` are valid examples. `file2.as`, `file3.as` and `file4.as` contain errors to check the error messages.

## Our work

Almog wrote the macro preprocessor independently. We divided the rest of the assembler between us.

