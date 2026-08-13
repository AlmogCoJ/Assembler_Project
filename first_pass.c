/* first_pass.c
   Reads one .am file and builds its symbol table, code image and data image. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "first_pass.h"
#include "instructions_f.h"
#include "instructions_f_f.h"
#include "kidud.h"
#include "line_parser.h"
#include "symbol_table.h"
#include "data_image.h"

#define FIRST_PASS_MAX_LINE 83
#define MAX_SOURCE_CHARS 80
#define IC_START 100
#define INSTRUCTION_SIZE 4

/* Checks if a source line has more than 80 characters. */
static int line_too_long(const char *line)
{
  int length;

  length = 0;
  while (is_line_end(line[length]) == 0)
    {
      length++;
    }

  if (length > MAX_SOURCE_CHARS)
    {
      return 1;
    }
  return 0;
}

/* Checks if fgets stopped before reading the whole line. */
static int line_was_cut(const char *line)
{
  int pos;

  pos = 0;
  while (line[pos] != '\0')
    {
      if (line[pos] == '\n')
        {
          return 0;
        }
      pos++;
    }

  if (pos == FIRST_PASS_MAX_LINE - 1)
    {
      return 1;
    }
  return 0;
}

/* Throws away the part of a long line that did not fit in the buffer. */
static void skip_line_rest(FILE *input, const char *line)
{
  int ch;

  if (line_was_cut(line) == 0)
    {
      return;
    }

  ch = fgetc(input);
  while (ch != '\n' && ch != EOF)
    {
      ch = fgetc(input);
    }
}

/* Checks a label and adds it to the symbol table. */
static int add_label(Symbol **table, const char *label, int value,
                     Symbol_kind symbol_kind, int line_number, int *error)
{
  const char *message;

  if (valid_label_name(label, &message) == 0)
    {
      printf("line %d: %s: %s\n", line_number, label, message);
      *error = 1;
      return 1;
    }

  if (find_symbol(*table, label) != NULL)
    {
      printf("line %d: %s: the label is already defined\n",
             line_number, label);
      *error = 1;
      return 1;
    }

  if (add_symbol(table, label, value, symbol_kind) == 0)
    {
      printf("line %d: failed to allocate the symbol table\n",
             line_number);
      return 0;
    }

  return 1;
}

/* Checks an .extern directive and adds its symbol to the table. */
static int handle_extern(Symbol **table, const char *line, int operands_at,
                         int line_number, int *error)
{
  char operand[MAX_LABEL_LENGTH + 2];
  const char *message;
  Symbol *symbol;

  if (single_operand(line, operands_at, operand) == 0)
    {
      printf("line %d: .extern expects one label name\n", line_number);
      *error = 1;
      return 1;
    }

  if (valid_label_name(operand, &message) == 0)
    {
      printf("line %d: %s: %s\n", line_number, operand, message);
      *error = 1;
      return 1;
    }

  symbol = find_symbol(*table, operand);
  if (symbol != NULL && symbol->kind != SYMBOL_EXTERNAL)
    {
      printf("line %d: %s: the symbol is already defined in this file\n",
             line_number, operand);
      *error = 1;
      return 1;
    }

  /* Repeating the same .extern directive is allowed. */
  if (symbol == NULL)
    {
      if (add_symbol(table, operand, 0, SYMBOL_EXTERNAL) == 0)
        {
          printf("line %d: failed to allocate the symbol table\n",
                 line_number);
          return 0;
        }
    }

  return 1;
}

/* Copies the instruction name and returns the part after it. */
static const char *instruction_operands(const char *line, char *name)
{
  int pos;
  int length;

  pos = skip_white(line);
  length = 0;

  while (is_white(line[pos]) == 0 && is_line_end(line[pos]) == 0)
    {
      if (length < MAX_LABEL_LENGTH)
        {
          name[length] = line[pos];
          length++;
        }
      pos++;
    }

  name[length] = '\0';
  return line + pos;
}

/* Runs the first pass on one expanded source file. */
int first_pass(const char *am_file)
{
  FILE *input;
  char line[FIRST_PASS_MAX_LINE];
  char label[MAX_LABEL_LENGTH + 2];
  char instruction_name[MAX_LABEL_LENGTH + 1];
  const char *statement;
  const char *operands;
  const char *message;
  const Instruction *ins;
  Operand curr_ope;
  Symbol *table;
  Data_image data_image;
  unsigned char *code_image;
  unsigned long kode;
  Line_kind kind;
  Directive dir;
  int line_number;
  int rest;
  int has_label;
  int operands_at;
  int data_size;
  int code_size;
  int IC;
  int DC;
  int error;

  input = fopen(am_file, "r");
  if (input == NULL)
    {
      printf("Failed to open AM file %s\n", am_file);
      return 1;
    }

  table = NULL;
  code_image = NULL;
  code_size = 0;
  clear_data_image(&data_image);
  IC = IC_START;
  DC = 0;
  line_number = 0;
  error = 0;

  while (fgets(line, sizeof(line), input) != NULL)
    {
      line_number++;

      if (line_too_long(line) == 1)
        {
          printf("line %d: line is longer than 80 characters\n",
                 line_number);
          error = 1;
          skip_line_rest(input, line);
          continue;
        }

      /* Comments and empty lines are ignored before looking for a label. */
      kind = classify_line(line);
      if (kind == LINE_BLANK || kind == LINE_COMMENT)
        {
          continue;
        }

      rest = find_label(line, label);
      if (rest != 0)
        {
          has_label = 1;
        }
      else
        {
          has_label = 0;
        }

      statement = line + rest;
      kind = classify_line(statement);
      message = NULL;
      operands_at = 0;
      data_size = 0;

      if (kind == LINE_DIRECTIVE)
        {
          if (directive_kind(statement, &operands_at, &dir) == 0)
            {
              printf("line %d: unknown directive\n", line_number);
              error = 1;
            }
          else if (dir == DIR_EXTERN)
            {
              /* A label before .extern has no meaning and is ignored. */
              if (handle_extern(&table, statement, operands_at,
                                line_number, &error) == 0)
                {
                  error = 1;
                  break;
                }
            }
          else if (dir == DIR_ENTRY)
            {
              /* A label before .entry is ignored. The second pass handles it. */
            }
          else
            {
              /* A data label gets the current DC before DC is advanced. */
              if (has_label == 1)
                {
                  if (add_label(&table, label, DC, SYMBOL_DATA,
                                line_number, &error) == 0)
                    {
                      error = 1;
                      break;
                    }
                }

              data_size = store_data(dir, statement, operands_at,
                                     &data_image, &message);
              if (message != NULL)
                {
                  printf("line %d: %s\n", line_number, message);
                  error = 1;
                }
              else
                {
                  DC += data_size;
                }
            }
        }
      else if (kind == LINE_INSTRUCTION)
        {
          /* A code label gets the current IC before IC is advanced. */
          if (has_label == 1)
            {
              if (add_label(&table, label, IC, SYMBOL_CODE,
                            line_number, &error) == 0)
                {
                  error = 1;
                  break;
                }
            }

          operands = instruction_operands(statement, instruction_name);
          ins = find_ins(instruction_name);

          if (ins == NULL)
            {
              printf("line %d: unknown instruction %s\n",
                     line_number, instruction_name);
              error = 1;
            }
          else if (ins_check(operands, ins) == 0)
            {
              printf("line %d: invalid operands for %s\n",
                     line_number, instruction_name);
              error = 1;
            }
          else
            {
              memset(&curr_ope, 0, sizeof(curr_ope));
              extract_insdata(&curr_ope, operands, ins);
              kode = kidud_instruction(ins, &curr_ope);

              if (store_kode(&code_image, &code_size, kode) == 0)
                {
                  printf("line %d: failed to allocate the code image\n",
                         line_number);
                  error = 1;
                  break;
                }
            }

          /* Every instruction takes four bytes, even if this line has an error. */
          IC += INSTRUCTION_SIZE;
        }
      else if (has_label == 1)
        {
          printf("line %d: %s: a label must be followed by a statement\n",
                 line_number, label);
          error = 1;
        }
    }

  if (error == 0)
    {
      /* At this point IC is ICF and DC is DCF. */
      update_data_symbols(table, IC);

      /*
       * The second pass will be called here later, before these values
       * are freed. It will receive input, table, data_image, code_image,
       * code_size, IC and DC.
       */
    }

  free(code_image);
  free_symbols(table);
  fclose(input);

  return error;
}
