#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

class Player{
    public:
        int row = 0;
        int col = 0;
        bool wizardHasKey = false;

        void reset(int startRow, int startCol);
        bool move(int rowChange, int colChange, const int map[12][22]);
        void collectKey();
        void draw(Texture2D texture, int mapX, int mapY, int tileSize) const;

};

#endif
