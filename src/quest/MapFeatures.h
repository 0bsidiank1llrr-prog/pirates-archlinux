#ifndef QUEST_MAPFEATURES_H
#define QUEST_MAPFEATURES_H

#include "game/GameTypes.h"

// The treasure-map quests on the feature map (g_featureMap): where each quest's X, its landmark and the scenery
// drawn on its map lie, and what a feature is called on the map.

// The treasure map's pictures (quest/TreasureMaps' art, loaded in this order of file names): what DescribeMapFeature
// returns, and the coast pieces the map is drawn with.
enum eMapFeatureIcon {
    MFI_NamedLandmark = 0,  // treasure_map_icon_skullrock.dds
    MFI_Geyser = 1,
    MFI_Tree = 2,           // also every feature without a picture of its own
    MFI_Water = 3,
    MFI_Hill = 4,
    MFI_Ship = 5,
    MFI_Treasure = 6,       // the X
    MFI_Trees = 7,          // treasure_map_icon_deadtree.dds
    MFI_Temple = 8,
    MFI_TotemPole = 9,
    MFI_CoastHorizontalLower = 10,
    MFI_CoastHorizontalUpper = 11,
    MFI_CoastInsideLL = 12,
    MFI_CoastInsideLR = 13,
    MFI_CoastInsideUL = 14,
    MFI_CoastInsideUR = 15,
    MFI_CoastOutsideLL = 16,
    MFI_CoastOutsideLR = 17,
    MFI_CoastOutsideUL = 18,
    MFI_CoastOutsideUR = 19,
    MFI_CoastVertLeft = 20,
    MFI_CoastVertRight = 21,
    MFI_Building = 24,      // a city or a cabin
    MFI_StoneHead = 25,     // treasure_map_icon_templ_head.dds
    MFI_Rock = 26,          // treasure_map_icon_rockarch.dds
    MAP_FEATURE_ICON_COUNT = 30,
};

// Marks each quest's X on the feature map, drops the features of the quests' maps that are cities (marking them
// as cities), and marks every city cell as a city.
void RefreshMapQuestFeatures();
// Picks the site of the quest: an inland X with an existing landmark near it (for a buried treasure or a relative,
// within a distance of the near position that grows with the difficulty and the tries), and ten pieces of scenery
// around the two.
void ChooseMapQuestSite(int quest, int nearXPosLo, int nearYPosLo);
// Whether the cell is one of the features (other than the landmark) on the map of an active quest.
bool IsMapQuestFeature(int xPosLo, int yPosLo);
// Ends the quest whose X is at the cell (quest 0 when none is) and clears its features from the feature map.
void RemoveMapQuestAt(int xPosLo, int yPosLo);
// Sets the feature's name in g_textFormatter (the cell's own feature, defaultFeature where it has none) and returns the
// feature's map icon.
int DescribeMapFeature(eMapFeature defaultFeature, int xPosLo, int yPosLo, eMapQuestType mapQuestType);

#endif
