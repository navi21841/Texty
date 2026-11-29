#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "editor.h"
#include "terminal.h"

struct editorConfig E;

#define MIN_ROWS 24
#define MIN_COLS 80

void editorWelcomeScreen(void)
{
    const int boxWidth = 48;
    const int boxHeight = 14;

    if (E.rows < MIN_ROWS || E.col < MIN_COLS)
    {
        clearscreen();
        printf("Terminal too small. Please resize to at least 80x24.\n");
        fflush(stdout);
        return;
    }

    int startRow = (E.rows - boxHeight) / 2;
    int startCol = (E.col - boxWidth) / 2;

    clearscreen();

    // Top border
    moveCursor(startRow, startCol);
    printf("╔");
    for (int i = 0; i < boxWidth - 2; i++)
        printf("═");
    printf("╗");

    // Bottom border
    moveCursor(startRow + boxHeight - 1, startCol);
    printf("╚");
    for (int i = 0; i < boxWidth - 2; i++)
        printf("═");
    printf("╝");

    // Vertical borders
    for (int i = 1; i < boxHeight - 1; i++)
    {
        moveCursor(startRow + i, startCol);
        printf("║");

        moveCursor(startRow + i, startCol + boxWidth - 1);
        printf("║");
    }

    // TEXTY title
    moveCursor(startRow + 3, startCol + 17);
    printf("\x1b[1;32mT E X T Y\x1b[0m");

    // Subtitle
    moveCursor(startRow + 5, startCol + 13);
    printf("\x1b[1;36m-- TEXT EDITOR --\x1b[0m");

    // Description
    moveCursor(startRow + 7, startCol + 11);
    printf("Where ideas become code.");

    // Version
    moveCursor(startRow + 9, startCol + 15);
    printf("\x1b[90mVERSION 0.1.0\x1b[0m");

    // Continue prompt
    moveCursor(startRow + 11, startCol + 13);
    printf("\x1b[1;32m[ PRESS ANY KEY ]\x1b[0m");
    HideCursor();

    fflush(stdout);
}

void editorDrawScreen(void)
{
    clearscreen();

    for (int y = 0; y < E.rows - 1; y++)
    {
        moveCursor(y, 0);

        if (y < E.numRows)
        {
            fwrite(E.row[y].chars, 1, E.row[y].size, stdout);
        }
        else
        {
            printf("~");
        }
    }

    moveCursor(E.rows - 1, 0);
    printf("\x1b[7m");
    printf(" TEXTY | VERSION 0.1.0 ");
    printf("%*s", E.col - 23, "");
    printf("\x1b[0m");

    moveCursor(E.cy, E.cx);

    fflush(stdout);
}

void editorInit(void)
{
    E.numRows = 0;
    E.row = NULL;
}

int editorInsertRow(int at)
{
    if (at < 0 || at > E.numRows)
    {
        return -1;
    }

    struct erow *newRow = realloc(E.row, sizeof(struct erow) * (E.numRows + 1));

    if (newRow == NULL)
    {
        return -1;
    }

    E.row = newRow;

    memmove(&E.row[at + 1], &E.row[at], sizeof(struct erow) * (E.numRows - at));
    E.row[at].size = 0;
    E.row[at].capacity = 0;
    E.row[at].chars = NULL;
    E.numRows++;

    return 0;
}

void InsertRowEnter(int at)
{
    if (at < 0 || at > E.numRows)
    {
        return;
    }
    struct erow *newRow = realloc(E.row, sizeof(struct erow) * (E.numRows + 1));

    if (newRow == NULL)
    {
        return;
    }

    E.row = newRow;

    memmove(&E.row[at + 1], &E.row[at], sizeof(struct erow) * (E.numRows - at));
    E.row[at].size = 0;
    E.row[at].capacity = 0;
    E.row[at].chars = NULL;
    E.numRows++;
    return;

}