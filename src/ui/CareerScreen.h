#ifndef UI_CAREERSCREEN_H
#define UI_CAREERSCREEN_H

// The pause menu's career page: wealth, ranks, the pirates defeated and their treasures found, the quests for the
// lost relatives and cities, the romance and the villains, each with points towards the achievement total. A
// click on an icon replays the scene of that achievement (the promotion, the duel, the dig, the wedding, ...). Runs
// until the page is left.
void ShowCareerScreen();
// The player's fame points, the number the sailing HUD shows over "Fame" and the career page as "Achievement
// Points": wealth points, the ranks won from Captain up, the pirates defeated and their treasures found, the best
// romance, the relatives and lost cities found (four each) and the pieces of the current quests' maps, Montalban.
int GetFamePoints();

#endif
