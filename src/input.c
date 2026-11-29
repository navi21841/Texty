
#include <stdio.h>
#include <unistd.h>
#include <ctype.h>

#include "input.h"
#include "editor.h"
#include "terminal.h"
#include "row.h"

#define NORMAL 0
#define ESCAPE 1
#define CSI 2

static int state = NORMAL;

void processKeypress(char c)
{
    switch (state)
    {
    case NORMAL:
        if ((unsigned char)c == 27)
        {
            state = ESCAPE;
        }
        else if (c == '\r' || c == '\n')
        {
            InsertRowEnter(E.cy + 1);
            E.cy++;
            E.cx = 0;
        }

        else if (isprint((unsigned char)c))
        {
            if (E.cy < E.numRows)
            {
                if (rowInsertChar(&E.row[E.cy], E.cx, c) == 0)
                {
                    E.cx++;
                }
            }
        }
        break;

    case ESCAPE:
        if (c == '[')
        {
            state = CSI;
        }
        else
        {
            state = NORMAL;
        }
        break;

    case CSI:
        switch (c)
        {
        case 'A': // UP
            if (E.cy > 0)
            {
                E.cy--;

                if (E.cx > E.row[E.cy].size)
                {
                    E.cx = E.row[E.cy].size;
                }
            }
            break;

        case 'B': // DOWN
            if (E.cy < E.numRows - 1)
            {
                E.cy++;

                if (E.cx > E.row[E.cy].size)
                {
                    E.cx = E.row[E.cy].size;
                }
            }
            break;

        case 'C': // RIGHT
            if (E.cy < E.numRows &&
                E.cx < E.row[E.cy].size)
            {
                E.cx++;
            }
            break;

        case 'D': // LEFT
            if (E.cx > 0)
            {
                E.cx--;
            }
            break;

        default:
            break;
        }

        state = NORMAL;
        break;
    }
}

char readChar(void)
{
    char c;

    while (read(STDIN_FILENO, &c, 1) != 1)
    {
    }

    return c;
}
