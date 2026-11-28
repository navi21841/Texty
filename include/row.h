#ifndef ROW_H
#define ROW_H

struct erow
{
    int size;
    int capacity;
    char *chars;
};

int rowInsertChar(struct erow *row, int at, char c);
#endif
