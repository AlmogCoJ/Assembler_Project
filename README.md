# Two Pass Assembler in C

An academic assembler written in ANSI C for an educational 32-bit instruction set. It expands macros, processes assembly source in two passes, resolves symbols, and produces object, entry, and external-reference files.

Developed by **Almog and Ido** for a Systems Programming Laboratory course.

## Features

- Macro definitions and expansion using `mcro` and `mcroend`.
- Macro-name validation, reserved-name checks, and duplicate-definition detection.
- Dynamic storage for macro bodies and the encoded instruction image.
- 27 instructions in R, I, and J formats, with 32-bit instruction encoding.
- Operand validation for registers, immediate values, labels, and separators.
- Symbol-table handling for code labels, data labels, entry symbols, and external symbols.
- Data directives: `.db`, `.dh`, `.dw`, and `.asciz`.
- Symbol directives: `.entry` and `.extern`.
- Line-numbered error diagnostics and support for multiple input files in one invocation.

## Authors and contributions

**Almog** independently implemented the macro preprocessor, including macro storage, validation, expansion, and memory management. He also contributed to the remaining assembler components, including instruction handling and encoding.

**Ido** co-developed the remaining assembler components. The work on the assembly passes and their supporting modules was divided between both authors.

## Assembly stages

```text
Assembly source (.as)
        |
        v
Macro preprocessor
        |
        v
Expanded source (.am)
        |
        v
First pass: validate source, build symbol table, encode instructions and data
        |
        v
Second pass: resolve labels, process entry symbols, record external references
        |
        v
Object file (.ob), entry file (.ent), external-reference file (.ext)
```

The object file is a textual representation of addresses and encoded bytes for the educational instruction set.

## Project layout

```text
.
├── README.md
├── Main.c
├── Pre_assembler.c / .h
├── First_pass.c / .h
├── Second_pass.c / .h
├── instructions_f.c / .h
├── instructions_f_f.c / .h
├── kidud.c / .h
├── line_parser.c / .h
├── symbol_table.c / .h
├── data_image.c / .h
├── Secondp_f.c / .h
├── Second_pass_ido_helper.c / .h
├── OUTPUTS.c / .h
├── makefile
└── tests/
    ├── file1.as ... file4.as
    ├── tesst.as
    └── sample output directories
```

## Build and run

Requirements: GCC, Make, and a Linux or Unix-style shell.

From the project root:

```bash
make
./assembler tests/file1.as
```

The makefile uses `gcc -ansi -Wall -pedantic`. Pass input filenames **including the `.as` extension**. Output files are written next to each input source.

To process several files:

```bash
./assembler tests/file1.as tests/tesst.as
```

To remove the compiled program and intermediate object files:

```bash
make clean
```

## Output files

| Extension | Contents | When written |
| --- | --- | --- |
| `.am` | Source after macro expansion | After successful preprocessing |
| `.ob` | Code and data sizes, addresses, and hexadecimal byte values | After successful assembly |
| `.ent` | Entry symbol names and addresses | When entry directives are processed successfully |
| `.ext` | External symbol names and reference addresses | When external symbols are referenced successfully |

The bundled sample object output for `file1.as` begins with:

```text
52 17
0100 40 48 65 00
0104 FB FF 22 35
0108 00 00 00 7C
```

The first line gives the sizes of the code and data images in bytes. Each subsequent line lists an address followed by encoded bytes.

## Example macro expansion

```asm
mcro LOAD_PAIR
add $1, $2, $3
move $3, $4
mcroend
LOAD_PAIR
hlt
```

The preprocessor removes the definition and replaces the macro call with its body:

```asm
add $1, $2, $3
move $3, $4
hlt
```

## Included test cases

The project includes input files, saved example outputs, and screenshots of error diagnostics for manual checks.

| Input | Purpose | Expected behavior |
| --- | --- | --- |
| `file1.as` | Instructions, data, entry symbols, and external references | Produce `.am`, `.ob`, `.ent`, and `.ext` files |
| `tesst.as` | Repeated macro expansion, branches, and data | Produce `.am`, `.ob`, and `.ent` files |
| `file2.as` | Invalid instruction syntax after macro expansion | Report a first-pass error |
| `file3.as` | Invalid macro definitions and reserved macro names | Report preprocessing errors |
| `file4.as` | Invalid operands, separators, directives, and strings | Report source errors |

Run these checks from the project root:

```bash
./assembler tests/file1.as tests/tesst.as
./assembler tests/file2.as tests/file3.as tests/file4.as
```

For example, compare the newly generated object file with the saved sample:

```bash
diff -u "tests/file1 output/file1.ob" tests/file1.ob
```
