#include "terminal.h"
#include "editor.h"
#include "input.h"
#include "row.h"

int main()
{
    enableRawMode();
    getWindowSize();
    editorInit();
    editorInsertRow(0);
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
        editorDrawScreen();
    }
    disableRawMode();

    return 0;
}