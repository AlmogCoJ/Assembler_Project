#ifndef DATA_IMAGE_H
#define DATA_IMAGE_H

#define MAX_DATA_BYTES 1000 /* the largest data image this assembler builds.
                               the booklet allows a maximum size to be assumed
                               for the memory image */

typedef struct /* the bytes that the data directives of one file store */
{
  unsigned char bytes[MAX_DATA_BYTES];
  int count; /* how many bytes are stored, which is also the data counter */
}Data_image;

/*-----prototypes---------*/

/* Empties a data image, before a new source file is read.
   receives: the image. must not be NULL. */
void clear_data_image(Data_image *image);

/* Stores the values of a data directive and checks its operands.
   receives: the directive name without its dot, the line, the index where
             the operands begin, the image to store into, and the address of
             a pointer for a message. none may be NULL.
   returns : the number of bytes that were stored, or zero. the message holds
             the error when there is one, and NULL when the name is simply
             not a data directive, which lets the caller tell the two cases
             apart. on an error nothing is stored, and the image is left
             exactly as it was. */
int store_data(const char *name, const char *line, int pos,
               Data_image *image, const char **message);

#endif
