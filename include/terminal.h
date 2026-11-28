#ifndef TERMINAL_H
#define TERMINAL_H

void enableRawMode(void);
void disableRawMode(void);
void getWindowSize(void);
void clearscreen(void);
void moveCursor(int row, int col);
void hideCursor(void);
void UnHideCursor(void);


#endif