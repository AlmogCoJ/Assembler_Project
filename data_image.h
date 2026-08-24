/* data_image.h
Header file for data_image.
This module stores the bytes created by .db, .dh, .dw and .asciz directives.
It checks the operands and tells the first pass how many bytes were added.
 */

#ifndef DATA_IMAGE_H
#define DATA_IMAGE_H

#include "line_parser.h"

#define MAX_DATA_BYTES 1000 /* maximum number of data bytes in one file */

/* Holds all the bytes created by the data directives. */
typedef struct
{
  unsigned char bytes[MAX_DATA_BYTES];
  int count; /* number of bytes currently stored */
} Data_image;

/*-----prototypes---------*/

/* Clear the data image before reading a new file. */
void clear_data_image(Data_image *image);

/* Check and store the data from .db, .dh, .dw or .asciz.
   Returns the number of bytes stored.
   If there is an error, returns 0, sets message and stores nothing. */
int store_data(Directive dir, const char *line, int pos,
               Data_image *image, const char **message);

#endif
