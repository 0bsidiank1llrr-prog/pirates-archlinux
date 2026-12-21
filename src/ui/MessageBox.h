#ifndef UI_MESSAGEBOX_H
#define UI_MESSAGEBOX_H

#include "game/GameTypes.h"
#include "render/SceneModel.h"

// The message box: the text in g_strBuffer, one line per '\n', shown at (x, y) over the scene until the player
// answers. Lines that start with a space are the options, numbered from 0. checks/lanes/messagebox.md describes the
// interface for its callers.

// Called each frame before the box's text is drawn (the scene behind the box); g_strBuffer is kept for it.
typedef void (*MessageBoxSceneFn)();
// Called each frame after the box is drawn, with the highlighted option (-1 for none).
typedef void (*MessageBoxFrameFn)(int highlighted);

// ShowMessageBox's results besides an option.
enum eMessageBoxResult {
    MBR_CANCELLED = -1,   // Escape (unless noEscape), or the game is quitting
    MBR_TIMED_OUT = -2,   // timeoutMs passed
    MBR_REGION_FIRST = 0x200,  // 0x200 .. MBR_REGION_END - 1: a click region's input, returned as it is
    MBR_REGION_END = 0x25a,
};
// timeoutMs: no timeout.
const unsigned int MESSAGE_BOX_NO_TIMEOUT = 0xffffffff;

// Shows the box with its top left text line at (x, y) (interface units); an odd y also draws the dialog frame
// around it. image: a picture (.dds / .pcx) drawn over the whole screen behind it, "" or NULL for none.
// disabledOptions: bit n greys option n out. timeoutMs: the box closes by itself after so long
// (MESSAGE_BOX_NO_TIMEOUT: never; with no option enabled a Continue button shows). defaultOption is highlighted at
// the start. playMusic plays the plunder music while it is up; noEscape keeps Escape from cancelling. Returns the
// option chosen, or an eMessageBoxResult.
int ShowMessageBox(int x, int y, const char* image, unsigned int disabledOptions, unsigned int timeoutMs,
                   MessageBoxSceneFn drawScene, MessageBoxFrameFn onFrame, int defaultOption, bool playMusic,
                   bool noEscape);
#ifdef PIRATES_MODERN
// Scene fades: the option the last box had highlighted when it closed (-1 for none), so that a polled copy of it
// (town/TownMenu's FadeIntoTownScene) is drawn as the player left it.
extern int g_lastMessageBoxHighlight;
#endif

// The picture shown beside a box's text (SetMessagePicture), by number: a base plus the index of what is shown.
enum eMessagePicture {
    PIC_NONE = -1,
    PIC_MODEL = 0,          // + index into g_messagePictureModels
    PIC_SHIP_CLASS = 100,   // + ship type (its hull kind), with the nation's flag
    PIC_TREASURE_FLEET = 126,
    PIC_VILLAIN = 200,      // + villain: below 30 portrait 36 + villain, below 40 portrait 20 + villain, else 15 +
    PIC_ITEM = 300,         // + item + level * SPECIAL_ITEM_COUNT
    PIC_BOUNTY = 400,       // + nation: the nation's flag
    PIC_NOTORIETY = 404,
    PIC_RANK = 500,         // + rank: captain (0..2), major .. duke (3..9)
    PIC_PORTRAIT = 600,     // + portrait (CreatePortraitModel)
    PIC_TOP_PIRATE = 636,   // + top pirate (1..9)
    PIC_RELATIVE = 646,     // + the number of relatives found
    PIC_MENDOZA = 655,
    PIC_MONTALBAN = 657,
    PIC_SPECIALIST = 658,   // + specialist
};
const int MESSAGE_PICTURE_GROUP = 100;  // a picture's group is picture - picture % MESSAGE_PICTURE_GROUP

// The 128-pixel portraits (CreatePortraitModel), by eVillain within each group.
enum ePortrait {
    PORTRAIT_TOP_PIRATE = 36,     // + V_HenryMorgan .. V_JackRackham: Morgan .. Rackam
    PORTRAIT_RELATIVE = 46,       // + the relative: sister, uncle, aunt, grandfather (QI_FirstRelative's order)
    PORTRAIT_CRIMINAL = 50,       // + eVillain - V_Chatterly: degenerate, embezzler, spy, extortionist, traitor
    PORTRAIT_EVIL_SPANIARD = 55,  // + eVillain - V_Mendoza: Mendoza, Raymondo, Montalban (the Marquis)
    PORTRAIT_SPECIALIST = 58,     // + the specialist's bit: carpenter .. cook
};

// A new model of the special item (its .nif), for drawing on the HUD; item + SPECIAL_ITEM_COUNT is the item's second,
// better kind.
SceneModelPtr CreateSpecialItemModel(int item);
// A new quad of the portrait (a 128-pixel .dds): 37..45 the top pirates, 46..49 the relatives, 50..57 the villains and
// the Marquis, 58..65 the specialists.
SceneModelPtr CreatePortraitModel(int portrait);
// Makes the picture the next boxes show (g_messagePictureId, the model in g_messagePicture) until a box closes; nation
// is the flag a ship flies (4 for pictures without one).
void SetMessagePicture(int picture, int nation);
// Draws the picture of the box (DrawMessagePicture's caller is the box's frame).
void DrawMessagePicture();
// The Continue button with its corner at (x, y): animated while the cursor is over it (unless noHover) with a
// "Continue" tip; regionId (not -1) adds a click region for it.
void DrawContinueButton(int y, bool noHover, int x, int regionId);

extern int g_messagePictureId;                  // eMessagePicture, PIC_NONE when there is none
extern SceneModelPtr g_messagePicture;
extern int g_bMessagePictureIsModel;            // set for the PIC_MODEL pictures and the villains below 30
extern SceneModel g_messagePictureModels[];
extern SceneModel g_continueButtonModel;
extern int g_continueButtonAnimation;           // 7 while the cursor is over it, else 0
#ifdef PIRATES_MODERN
extern double g_continueButtonAnimationMs;  // exact ms (whole ms held the pose above 1000 frames a second)
#else
extern int g_continueButtonAnimationMs;
#endif
extern bool g_bNoCopyrightNotice;               // the pause menu's boxes leave out the copyright lines

#endif
