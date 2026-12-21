#ifndef UI_LOGSCREEN_H
#define UI_LOGSCREEN_H

// The pause menu's log page: the entries of g_eventLog whose type has a bit in showTypes (the types with a bit in
// unhideTypes are shown from now on), newest last, scrolled with a scrollbar when they do not fit, the nations each
// entry pleased beside it; and the international relations (the treaties and wars between the four nations) down
// the left. Runs until the page is left. With backdrop 0 it is the logbook page (game/EventLog's ShowLogbookPage)
// instead, which ShowMap uses to format one entry. colour is passed by both callers and read by neither function
// (no stack argument past x is read in either body).
void ShowLogScreen(int backdrop, const char* image, int showTypes, int unhideTypes, int x, unsigned int colour);

#endif
