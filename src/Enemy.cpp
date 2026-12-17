#include "Enemy.h"
#include <array>

// this function helps reset the enemy when levels change or new game
void Enemy::reset(int startRow, int startCol){
    row = startRow;
    col = startCol;
    timer = 0.0f;
}

// this functions updates the enemy
void Enemy::update(float elapse, const int map[12][22], RNG141& random){
    timer += elapse;


    if(timer < 0.3f){
        return; // quit if there is too little time reaming
    }

    timer = 0.0f;

    // vector arrays for directions up down right left
    std::array<int, 4> changeRow = {-1, 1, 0, 0};
    std::array<int, 4> changeCol = {0, 0, -1, 1};

    // vectory arrays for tiles that enemy can move to 
    std::array<int, 4> rowsPossible = {};
    std::array<int, 4> colsPossible = {};


    // counter varaible to store possible move spots
    int counter = 0;
    // go through all possiblitles using for loop
    for(int i = 0; i < 4; i++){
        int nextRow = row + changeRow[i];
        int nextCol = col + changeCol[i];

        // check if next spot is valid
        if(nextRow >= 0 && nextRow < 12 && nextCol >= 0 && nextCol < 22 && map[nextRow][nextCol] != 1){
            rowsPossible[counter] = nextRow;
            colsPossible[counter] = nextCol;
            counter += 1;
        }
    }

    //check if there are valid spots to move to
    if(counter > 0){   
        // select a random choice to move onto
        int choice = random.getRandom(0, counter - 1);
        row = rowsPossible[choice];
        col = colsPossible[choice];
    }
}

// function to see if enemy and player are on same tiles
bool Enemy::playerCaught(int playerRow, int playerCol) const{
    if(row == playerRow && col == playerCol){
        return true;
    }

    return false;
}

void Enemy::draw(Texture2D texture, int mapX, int mapY, int tileSize) const{
    DrawTexturePro(texture, {0,0,(float)texture.width, (float)texture.height}, 
        {
            (float)(mapX + col * tileSize),
            (float)(mapY + row * tileSize),
            (float)tileSize, 
            (float)tileSize
        },
        {0,0},0,WHITE);
}