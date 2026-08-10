#ifndef DATA_IMAGE_H
#define DATA_IMAGE_H

/*-----prototypes---------*/

/* Counts the memory a data directive takes, and checks its operands.
   receives: the directive name without its dot, the line, the index where
             the operands begin, and the address of a pointer for a message.
   returns : the number of bytes the directive stores, or zero. the message
             holds the error when there is one, and NULL when the name is
             simply not a data directive, which lets the caller tell the two
             cases apart. */
int count_data(const char *name, const char *line, int pos,
               const char **message);

#endif
