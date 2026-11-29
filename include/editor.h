#include "row.h"
#ifndef EDITOR_H
#define EDITOR_H

struct editorConfig
{
    int rows;
    int col;
    int cx;
    int cy;

    int numRows;
    struct erow *row;
};

extern struct editorConfig E;

void editorWelcomeScreen(void);
void editorDrawScreen(void);
void editorInit(void);
int editorInsertRow(int at);
void InsertRowEnter(int at);
#endif