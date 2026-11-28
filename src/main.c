#include "terminal.h"
#include "editor.h"
#include "input.h"

int main()
{
    enableRawMode();
    getWindowSize();
    clearscreen();

    editorWelcomeScreen();
    UnHideCursor();

    readChar();
    editorDrawScreen();
    while (1)
    {
        char c = readChar();

        if (c == 'q')
        {
            break;
        }
        processKeypress(c);
    }
    disableRawMode();

    return 0;
}