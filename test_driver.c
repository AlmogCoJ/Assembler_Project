/* Temporary test program for first_pass. It is not a part of the submitted
   assembler, where the real main lives in assembler.c. */

#include <stdio.h>
#include "first_pass.h"

int main(int argc, char *argv[])
{
  FILE *input;
  Symbol *table;    /* head of the symbol table */
  Data_image image; /* the bytes the data directives of this file store */
  int icf;          /* final instruction counter */
  int dcf;          /* final data counter */
  int had_error;    /* did first_pass report an error */

  if (argc < 2)
    {
      printf("There was no input file\n");
      return 1;
    }

  input = fopen(argv[1], "r");
  if (input == NULL)
    {
      printf("Failed to open file %s\n", argv[1]);
      return 1;
    }

  had_error = first_pass(input, &table, &image, &icf, &dcf);

  printf("\nICF = %d   DCF = %d   (image holds %d bytes)\n\n",
         icf, dcf, image.count);
  print_symbols(table);
  if (had_error)
    {
      printf("\nfirst pass found errors\n");
    }

  free_symbols(table);
  fclose(input);
  return had_error;
}
