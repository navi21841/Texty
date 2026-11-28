#include "terminal.h"
#include "input.h"

int main()
{
    enableRawMode();
    getWindowSize();
    clearscreen();

    readChar();

    disableRawMode();

    return 0;
}