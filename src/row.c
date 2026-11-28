#include <stdlib.h>
#include <string.h>

#include "row.h"

int rowInsertChar(struct erow *row, int at, char c)
{
    if (at < 0 || at > row->size)
    {
        return -1;
    }

    // Allocate more memory if the row is full
    if (row->size == row->capacity)
    {
        int newCapacity = row->capacity == 0 ? 8 : row->capacity * 2;

        char *newChars = realloc(row->chars, sizeof(char) * newCapacity);

        if (newChars == NULL)
        {
            return -1;
        }

        row->chars = newChars;
        row->capacity = newCapacity;
    }

    // Shift existing characters one position to the right
    memmove(&row->chars[at + 1],
            &row->chars[at],
            row->size - at);

    // Insert the new character
    row->chars[at] = c;

    // Update the row size
    row->size++;

    return 0;
}