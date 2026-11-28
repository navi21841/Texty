#ifndef TERMINAL_H
#define TERMINAL_H

void enableRawMode(void);
void disableRawMode(void);
void getWindowSize(void);
void clearscreen(void);
void moveCursor(int row, int col);
void HideCursor(void);
void UnHideCursor(void);


#endif