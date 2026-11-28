#include "terminal.h"
#include "editor.h"
#include "input.h"

int main()
{
    enableRawMode();
    getWindowSize();
    clearscreen();

    editorWelcomeScreen();

    readChar();

    disableRawMode();

    return 0;
}