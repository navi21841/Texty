#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>

#include "terminal.h"
#include "editor.h"

struct termios orig;

void enableRawMode()
{
    if (tcgetattr(STDIN_FILENO, &orig) == -1)
    {
        perror("tcgetattr");
        exit(1);
    }

    struct termios raw = orig;

    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON | IGNCR | INLCR | PARMRK);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag &= ~(CSIZE | PARENB);
    raw.c_cflag |= CS8;
    raw.c_lflag &= ~(ECHO | ECHONL | ICANON | ISIG | IEXTEN);

    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &raw) == -1)
    {
        perror("tcsetattr");
        exit(1);
    }
}

void disableRawMode()
{
    if (tcsetattr(STDIN_FILENO, TCSANOW, &orig) == -1)
    {
        perror("tcsetattr");
    }
}

void getWindowSize()
{
    struct winsize ws;

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1)
    {
        perror("GetWindowSize");
        exit(1);
    }

    E.rows = ws.ws_row;
    E.col = ws.ws_col;
}

void clearscreen()
{
    printf("\x1b[2J\x1b[H");
    fflush(stdout);
}

void moveCursor(int row, int col)
{
    printf("\x1b[%d;%dH", row + 1, col + 1);
    fflush(stdout);
}
void HideCursor(void){
    printf("\x1b[?25l");
}
void UnHideCursor(void){
    printf("\x1b[?25h");
}