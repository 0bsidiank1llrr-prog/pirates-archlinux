#ifndef GAME_NAMEKEYBOARD_H
#define GAME_NAMEKEYBOARD_H

// An on-screen keyboard of 4 rows of 10 keys for typing a name, laid out for the window and holding a copy of the
// player's name. Nothing in the game reads it: only its set-up is left (called once by CreateWorldScene).

const int NAME_KEYBOARD_ROWS = 4;
const int NAME_KEYBOARD_COLUMNS = 10;
const int NAME_KEYBOARD_NAME_SIZE = 40;

extern int g_nameKeyboardRowY[NAME_KEYBOARD_ROWS];
extern int g_nameKeyboardColumnX[NAME_KEYBOARD_COLUMNS];
extern char g_nameKeyboardName[NAME_KEYBOARD_NAME_SIZE];
extern int g_nameKeyboardNameLength;

// The rows from 5/12 of the window's height down, the columns from 2/14 of its width across; the name from
// g_playerName.
void SetUpNameKeyboard();

#endif
