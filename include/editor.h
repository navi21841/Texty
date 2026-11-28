#include "row.h"
#ifndef EDITOR_H
#define EDITOR_H

struct editorConfig
{
    int rows;
    int col;
    int cx;
    int cy;
};

extern struct editorConfig E;

void editorWelcomeScreen(void);
void editorDrawScreen(void);
#endif