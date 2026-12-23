#include "sneak/SneakDemo.h"

#include "core/TextFormat.h"
#include "game/GameGlobals.h"
#include "sneak/SneakAroundTown.h"
#include "ui/MessageBox.h"
#include "ui/PadGlyphs.h"

int RunSneakDemo()
{
#ifdef PIRATES_MODERN
    // With the pad, its stick and triggers (sneak/SneakSupport.cpp).
    g_textFormatter.SetText(ChoosePrompt("Escape From Cartagena Prison!\n\nUse arrow keys to turn/move.\n"
                                         "Use shift-arrow to run.\nAvoid the guard lanterns!\nGet out of town!\n",
                                         "Escape From Cartagena Prison!\n\nUse <LS> to turn/move.\n"
                                         "Hold <LT> or <RT> to run.\nAvoid the guard lanterns!\nGet out of town!\n"));
#else
    g_textFormatter.SetText("Escape From Cartagena Prison!\n\nUse arrow keys to turn/move.\nUse shift-arrow to run.\n"
                            "Avoid the guard lanterns!\nGet out of town!\n");
#endif
    g_textFormatter.AppendText("Choose difficulty:\n Argh (sneak in)\n Aaargh! (sneak out)\n Aaaaargh!!!\n");
    int choice = ShowMessageBox(g_hudWidth / 2 + 24, g_hudHeight / 4, "hostage.pcx", 0,
                                (unsigned long)-1, NULL, NULL, -1, 0, 0);
    g_difficulty = choice;
    if (choice != -1) {
        // The odd choices sneak out of town.
        choice = SneakAroundTown(SNEAK_TEST_TOWN, NAT_Spanish, 0, choice & 1);
    }
    return choice;
}
