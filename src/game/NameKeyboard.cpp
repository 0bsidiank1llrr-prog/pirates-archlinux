#include "game/NameKeyboard.h"

#include <string.h>

#include "game/GameGlobals.h"

int g_nameKeyboardRowY[NAME_KEYBOARD_ROWS];
int g_nameKeyboardColumnX[NAME_KEYBOARD_COLUMNS];
char g_nameKeyboardName[NAME_KEYBOARD_NAME_SIZE];
int g_nameKeyboardNameLength;

void SetUpNameKeyboard() {
    for (int row = 0; row < NAME_KEYBOARD_ROWS; row++) {
        g_nameKeyboardRowY[row] = (int)((row + 5) * (float)g_interfaceHeight * (1.0f / 12.0f));
    }
    for (int column = 0; column < NAME_KEYBOARD_COLUMNS; column++) {
        g_nameKeyboardColumnX[column] = (int)((column + 2) * (float)g_interfaceWidth * (1.0f / 14.0f));
    }
#ifdef PIRATES_BUGFIX
    // The buffer holds NAME_KEYBOARD_NAME_SIZE - 1 characters; the original copied the whole name.
    strncpy(g_nameKeyboardName, g_playerName.text.m_chars, NAME_KEYBOARD_NAME_SIZE - 1);
    g_nameKeyboardName[NAME_KEYBOARD_NAME_SIZE - 1] = '\0';
#else
    strcpy(g_nameKeyboardName, g_playerName.text.m_chars);
#endif
    g_nameKeyboardNameLength = (int)strlen(g_nameKeyboardName);
}
