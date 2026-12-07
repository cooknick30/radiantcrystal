#ifndef GUARD_FRUIT_TREE_H
#define GUARD_FRUIT_TREE_H

void SetFruitTreeMetatiles(bool8 redrawMetatile);
void SetFruitTreeMetatilesOnConnectedMap(int x, int y, struct MapHeader const *connectedMapHeader, int x2, int y2, int width, int height);

void Crystal_UpdateFruitTreeSprite(u8 objectEventId);
void Crystal_UpdateFruitTreeSprites(void);

#endif // GUARD_FRUIT_TREE_H
