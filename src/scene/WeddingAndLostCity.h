#ifndef SCENE_WEDDINGANDLOSTCITY_H
#define SCENE_WEDDINGANDLOSTCITY_H

class SceneModel;

// The wedding in the city's church: the player and his bride before the abbot, under swords and petals, by the
// fountain. When either model is not passed the scene makes both (the player dressed for his rank with the city's
// nation, the city's daughter) and deletes them after. Escape, Space, Return or a click skip it.
void PlayWeddingScene(int cityIndex, SceneModel* player, SceneModel* bride);
// The lost city found: the player, his first mate and two crewmen. Without a player model the scene makes one and
// deletes it after.
void PlayLostCityScene(SceneModel* player);

#endif
