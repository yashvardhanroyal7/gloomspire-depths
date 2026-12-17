#ifndef ENEMY_H
#define ENEMY_H

#include "cs141random.h"
#include "raylib.h"

class Enemy{
    public: 
        void reset(int startRow, int startCol);
        void update(float elapse, const int map[12][22], RNG141& random);
        bool playerCaught(int playerRow, int playerCol) const;
        void draw(Texture2D texture, int mapX, int mapY, int tileSize) const;
    

    // private bcz we dont want to give access to anyone for these vars
    private:
        int row = 0;
        int col = 0;
        float timer = 0.0f;
};

#endif