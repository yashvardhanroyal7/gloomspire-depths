#include "Player.h"

// function to reset player when switching levels, etc
void Player::reset(int startRow, int startCol){
    row = startRow;
    col = startCol;
    wizardHasKey = false;
}
// function to approve player movement onto next spot
bool Player::move(int rowChange, int colChange, const int map[12][22]){
    if(rowChange == 0 && colChange == 0){
        return false;
    }


    // positions for next spot on grid
    int nextRow = row + rowChange;
    int nextCol = col + colChange;

    // check if next spots are valid
    if(nextRow >= 0 && nextRow < 12 && nextCol >= 0 && nextCol < 22 && map[nextRow][nextCol] != 1){
        row = nextRow;
        col = nextCol;

        return true; //return true if it is a valid spot to move onto
    }

    return false;
}

// function to collect key
void Player::collectKey(){
    wizardHasKey = true;
}

void Player::draw(Texture2D texture, int mapX, int mapY, int tileSize) const{
    DrawTexturePro(texture, {0, 0, (float)texture.width, (float)texture.height},
    {
        (float)(mapX + col * tileSize),
        (float)(mapY + row * tileSize),
        (float)tileSize,
        (float)tileSize   
    }, {0,0}, 0, WHITE);
}