#include <stdio.h>
#include <unistd.h>

#include "input.h"
#include "editor.h"
#include "terminal.h"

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
        else
        {
            printf("\r\nOrdinary key: %c\r\n", c);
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
        case 'A':
            if (E.cy > 0)
            {
                E.cy--;
                moveCursor(E.cy, E.cx);
            }
            break;

        case 'B':
            if (E.cy < E.rows - 1)
            {
                E.cy++;
                moveCursor(E.cy, E.cx);
            }
            break;

        case 'C':
            if (E.cx < E.col - 1)
            {
                E.cx++;
                moveCursor(E.cy, E.cx);
            }
            break;

        case 'D':
            if (E.cx > 0)
            {
                E.cx--;
                moveCursor(E.cy, E.cx);
            }
            break;

        default:
            printf("Unknown Key\r\n");
        }

        state = NORMAL;
        break;
    }
}

void readChar()
{
    char c;
    ssize_t n;

    while (1)
    {
        n = read(STDIN_FILENO, &c, 1);

        if (n == 1)
        {
            if (c == 'q')
            {
                break;
            }

            processKeypress(c);
            fflush(stdout);
        }
    }

    fflush(stdout);
}