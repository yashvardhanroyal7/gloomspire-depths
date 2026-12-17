/// @file game.cpp
/// @brief CS 141 Group Project Base Template

// For raylib graphics
#include "raylib-cpp.hpp"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
#include "cs141random.h"
#include "src/Player.h"
#include "src/Enemy.h"

// C++ Libraries
RNG141 rng;

// Targeted namespace inclusions
using std::string;

// function to add actions to a file
void recordCheckPoints(std::ofstream& actions, int level, const string& current){
    actions << "Current Level: " << level << " -> " << current << '\n';
    actions.flush(); // forces data to be added right away to the file
}

// Level load helper function to load all 5 different levels
bool loadLevelHelper(int level, int map[12][22], Player& wizard, Enemy& enemy, std::vector<int>& keyRowL, std::vector<int>& keyColL){
    // this varaible will store file path to level layouts
    string levelPath = "assets/level" + std::to_string(level) + "Layout.txt";

    std::ifstream levelF(levelPath);

    //check if file opens or not
    if(!levelF.is_open()){
        std::cerr << "Could not open this file: " << levelPath << std::endl;
        return false;
    }
    
    
    // we need to reset previous locations from previous levels
    keyRowL.clear();
    keyColL.clear();

    int startNum = 0;
    int startRow = 0;
    int startCol = 0;
    int enemyRow = 0;
    int enemyCol = 0;
    int enemyNum = 0;
    int doorNum = 0;

    // go through the matrix 
    for(int i = 0; i < 12; i++){
        for(int j = 0; j < 22; j++){
            // check if valid grid numbers are being requested
            // if any number less than 0 or 5 then false (no sprite assigned to these numbers)
            if(!(levelF >> map[i][j]) || map[i][j] < 0 || map[i][j] > 5){
                return false;
            }

            //wizard position
            if(map[i][j] == 2){
                startRow = i;
                startCol = j;
                startNum++;
            }
            // check for door
            else if(map[i][j] == 3){
                doorNum++;   
            }
            // check for keys
            else if(map[i][j] == 4){
                keyRowL.push_back(i);
                keyColL.push_back(j);
                map[i][j] = 0;
            }
            // check for enemy
            else if(map[i][j] == 5){
                enemyRow = i;
                enemyCol = j;
                enemyNum++;
                map[i][j] = 0;
            }
        }
    }
    
    // Reject incomplete layouts before choosing a random key location.
    if (startNum != 1 || enemyNum != 1 || doorNum != 1 || keyRowL.empty()) {
        std::cerr << "Invalid level " << level
                  << ": expected one player, one enemy, one door, and at least one key."
                  << std::endl;
        return false;
    }

    // reset player and enemy positions
    wizard.reset(startRow, startCol);
    enemy.reset(enemyRow, enemyCol);

    return true;
}

int main() 
{
    // Define base 16:9 resolution (matches zyBooks/cloud IDE optimal size)
    const int screenWidth = 960;
    const int screenHeight = 540;
    // used for if else statements to determine which screen is on

    // ==========================================================================
    // OBJECT INSTANTIATION PHASE
    // Useful for objects that do not need to be created within the game loop.
    // ==========================================================================
    
    // Initialize the window using the raylib-cpp wrapper
    raylib::Window window(screenWidth, screenHeight, "CS 141 Group Project");
    window.SetTargetFPS(60);

    //Initialize audio
    InitAudioDevice();

    //Load sound effects
    Sound chestSound = LoadSound("assets/audio/chest.wav");
    Sound doorSound = LoadSound("assets/audio/door.ogg");
    Sound loseSound = LoadSound("assets/audio/lose.wav");
    Sound winSound = LoadSound("assets/audio/win.wav");


    //Load images for the sprites
    Texture2D floor = LoadTexture("assets/Sprites/tileFloor.png");
    Texture2D wall = LoadTexture("assets/Sprites/wall.png");
    Texture2D chest = LoadTexture("assets/Sprites/chest.png");
    Texture2D wizardTexture = LoadTexture("assets/Sprites/wizard.png");
    Texture2D door = LoadTexture("assets/Sprites/door.png");
    Texture2D enemyTexture = LoadTexture("assets/Sprites/enemy2.png");

    // Instantiate non-dynamic Text objects
    raylib::Text titleText("Group Project Fall 2026!", 30, raylib::Color::RayWhite());
    int titleSize = 40;
    int mapX = 40;
    int mapY = 50;

    // the 10x10 grid for map
    int map[12][22];
    


    // intitate our Player + Enemy object
    Player wizard;
    Enemy enemy;
    // location for our randomly postioned keys
    std::vector<int> keyRowL;
    std::vector<int> keyColL;

    // var to track current level of players
    int currentLevel = 1; //starts with layout 1

    // declare keySpot
    int keySpot = 0;
    
    

    // variable for different screen
    // 0 = title
    // 1 = menu
    // 2 = instructions screen
    // 3 = game 
    // 4 = level passed screen
    // 5 = time screen (game lose)
    // 6 = quit 
    int screen = 0;

    // timer (need to implement better)
    float timeRemaining = 30.0f;

    // strings to append to our file for game requirments
    string loseReason;
    // make file to input into for game requirments
    std::ofstream actions("src/Actions.txt");

    if(!actions.is_open()){
        // send to screen 7 if actions cannot be opened
        screen = 7;
    }
    else{
        actions << "\n --->NEW SESSION<--- \n";
        recordCheckPoints(actions, currentLevel, "Game Opened");
    }



    // Main game loop
    while (!window.ShouldClose()) 
    {
        // ==========================================
        // PHASE: UPDATE LOGIC & ACT ON USER INPUT
        // ==========================================
        
        // Toggle fullscreen on F11 press
        if (raylib::Keyboard::IsKeyPressed(KEY_F11)) 
        {
            window.ToggleFullscreen();
        }


        //---------------MOVEMENT FOR WIZARD-------------------------
        // varaible's to move-to blocks so that we can check if they are walls or not and valid blocks
        if(screen == 0){

            // pressing enter for title screen
            if(IsKeyPressed(KEY_ENTER)){
                // set the screen to 1
                screen = 1;
                recordCheckPoints(actions, currentLevel, "Opened Home Screen");
            }

        }
        // screen 1
        else if(screen == 1){
            //menu screen
            if(IsKeyPressed(KEY_ONE)){
                currentLevel = 1;
                if(!loadLevelHelper(currentLevel, map, wizard, enemy, keyRowL, keyColL)){
                    screen = 7; // set screen at 7 if game fails to load
                }
                else{
                    keySpot = rng.getRandom(0, static_cast<int>(keyRowL.size())-1); // find random key position
                    timeRemaining = 30.0f; // set the timer
                    screen = 3; // set to game screen
                    recordCheckPoints(actions, currentLevel, "Game Started");
                    recordCheckPoints(actions, currentLevel, "Level Started");
                }
            }

            // screen 2 
            else if (IsKeyPressed(KEY_TWO)){
                screen = 2;
                recordCheckPoints(actions, currentLevel, "Opened Instructions");
            }
            // screen 3
            else if(IsKeyPressed(KEY_THREE)){
                screen = 6;
                recordCheckPoints(actions, currentLevel, "Opened quit screen");
            }
        }

        else if(screen == 2){
            // instructions page
            if(IsKeyPressed(KEY_B)){
                screen = 1;
                recordCheckPoints(actions, currentLevel, "Back to Home Menu");
            }
        }

        else if(screen == 3){
            // this is game screen so start timer
            timeRemaining -= GetFrameTime();

            // statment to check if time is up
            if(timeRemaining <= 0){

                timeRemaining = 0;
                // move to lose screen
                recordCheckPoints(actions, currentLevel, "Game lost: time out");
                loseReason = "Your time has run out my friend.";
                screen = 5;
                PlaySound(loseSound);
                
                
            }
            else{

                int rowChange = 0;
                int colChange = 0;
                
                // keys for moving are: WASD
                if(raylib::Keyboard::IsKeyPressed(KEY_W)){
                    rowChange = -1; // move up one
                }
                else if(raylib::Keyboard::IsKeyPressed(KEY_S)){
                    rowChange = 1; // move down one
                }
                else if(raylib::Keyboard::IsKeyPressed(KEY_A)){
                    colChange = -1; // move left one
                }
                else if(raylib::Keyboard::IsKeyPressed(KEY_D)){
                    colChange = 1; // move right one
                }
                
                // if there needs to be movement, then call wizard move function
                if(rowChange != 0 || colChange != 0){
                    wizard.move(rowChange, colChange, map);
                }

                // code for enemy cathcing wizard or not
                if(!enemy.playerCaught(wizard.row, wizard.col)){
                    enemy.update(GetFrameTime(), map, rng);
                }
                if(enemy.playerCaught(wizard.row, wizard.col)){
                    loseReason = "The enemy has caught you";
                    screen = 5;
                    PlaySound(loseSound);
                    recordCheckPoints(actions, currentLevel, "Game lost: enemy caught you!");
                }


                // this logic "collects" the key when wizard reaches the chest spots
                if(screen == 3 && !wizard.wizardHasKey && wizard.row == keyRowL[keySpot] && wizard.col == keyColL[keySpot]){
                    wizard.collectKey();
                    PlaySound(chestSound);
                    recordCheckPoints(actions, currentLevel, "Key Collected");
                }
                //also check if wizard is at door AND has the key -> to pass the level
                if(screen == 3 && map[wizard.row][wizard.col] == 3 && wizard.wizardHasKey){
                    // the level passed screen if wizard gets to the door
                    PlaySound(doorSound);
                    recordCheckPoints(actions, currentLevel, "Level Completed");
                    if(currentLevel == 5){
                        screen = 4; // set to final screen if passed all levels
                        recordCheckPoints(actions, currentLevel, "Game won!");
                        PlaySound(winSound);
                    }

                    else{
                        // move up one level
                        currentLevel += 1;

                        if(!loadLevelHelper(currentLevel, map, wizard, enemy, keyRowL, keyColL)){
                            screen = 7; // set screen to 7 if fails to load
                        }
                        else{
                            keySpot = rng.getRandom(0, static_cast<int>(keyRowL.size())-1); // set random key position
                            timeRemaining = 30.0f;
                        }
                    }
                }
            }
        }

        // check if screen are at passed or lost 
        else if(screen == 4 || screen == 5 || screen == 7){
            // to move on 
            if(IsKeyPressed(KEY_ENTER)){
                screen = 1;
            }
        }
        else if(screen == 6){
            // to check for quitting
            if(IsKeyPressed(KEY_Y)){
                // break to quit out of the main game loop
                recordCheckPoints(actions, currentLevel, "Quit Game");
                break;
            }
            if(IsKeyPressed(KEY_N)){
                // user doesnt want to quit... take back to main screen
                recordCheckPoints(actions, currentLevel, "Did not quit Game");
                screen = 1;
            }
        }
        
        //---------------MOVEMENT FOR WIZARD END-----------------------






        // ==========================================
        // PHASE: DRAWING
        // ==========================================
        
        window.BeginDrawing();
        // load sprites for walls, wizard, door, chest .. etc
        // loading screen for options of play, instructions, and quit
    
        window.ClearBackground(raylib::Color::RayWhite());

        
        
        
        
        
        


        //--------------DRAWING MAP-----------------------
        // set background to white
        
        
        // using double for loop, we draw our map based on grid positions

        if(screen == 0){
            window.ClearBackground(raylib::Color::Black());

            raylib::Vector2 textDims = titleText.MeasureEx();

            int titleX = (window.GetWidth() - textDims.x)/2;
            int titleY = (window.GetHeight() - textDims.y)/2;

            titleText.Draw(titleX, titleY);

            DrawText("Press ENTER", 400, 300, 25, WHITE);

        }
        else{
            window.ClearBackground(raylib::Color::White());

            if(screen == 1){

                window.ClearBackground(Color{20, 15, 40, 255});
                DrawRectangleLinesEx({30, 30, 900, 480}, 4, GOLD);
                DrawRectangleLinesEx({40, 40, 880, 460}, 2, PURPLE);

                DrawText("GLOOMSPIRE DEEPTHS", 180, 85, 50, GOLD);
                DrawText("Find the Key. Escape the Dungeon.", 290, 150, 22, LIGHTGRAY);
                DrawLine(230, 195, 730, 195, GOLD);
                DrawText("[1] START GAME", 355, 235, 30, WHITE);
                DrawText("[2] INSTRUCTIONS", 355, 295, 30, WHITE);
                DrawText("[3] QUIT GAME", 355, 355, 30, WHITE);
                DrawText("Use the number keys to selects an option", 275, 440, 18,  LIGHTGRAY);



               
            }
            else if(screen == 2){
                window.ClearBackground(Color{20, 15, 40, 255});
                DrawRectangleLinesEx({30, 30, 900, 480}, 4, GOLD);
                DrawRectangleLinesEx({40, 40, 880, 460}, 4, PURPLE);
                DrawText("INTRUCTIONS", 340, 65, 45, GOLD);
                DrawLine(180, 130, 780, 130, GOLD);
                DrawText("1. MOVEMENT", 150, 165, 25, GOLD);
                DrawText("Use W, A, S, D to move the wizard", 180, 200, 22, WHITE);
                DrawText("2. FIND THE KEY", 150, 250, 25, GOLD);
                DrawText("3. AVOID ENEMIES", 150, 325, 25, GOLD);
                DrawText("Avoid enemies at all costs!", 180, 355, 22, WHITE);
                DrawText("Collect the key from the chest and go to the door", 180, 285, 22, WHITE);
                DrawText("4. ESCAPE", 150, 390, 25, GOLD);
                DrawText("Reach the door with the key before time runs out!", 180, 420, 20, WHITE);
                DrawText("Press B to return to main menu", 280, 460, 18, LIGHTGRAY);
            }

            else if(screen == 3){
                window.ClearBackground(raylib::Color::DarkPurple());
                for(int i = 0; i < 12; i++){
                    for(int j = 0; j < 22; j++){
                        

                        // x & y coordinate varaibles to draw everyhting
                        int x = mapX + j * titleSize;
                        int y = mapY + i * titleSize;

                        //  base varaible for changing sprites
                        Texture2D tileS = floor;

                        // check for wall positions
                        if(map[i][j] == 1){
                            tileS = wall;
                        }
                        // locaiton for door
                        else if(map[i][j] == 3){
                            tileS = door;
                        }

                        
                        
                        // to draw whichever Tile was choosed 
                        DrawTexturePro(tileS, {0,0,(float)tileS.width, (float)tileS.height},
                        {(float)x, (float)y, (float)titleSize, (float)titleSize}, {0,0}, 0, WHITE);
                        

                    }
                }
                //--------------DRAWING MAP END-----------------------

                // Drawing the key
                // change to if so that it disappears after wizardHasKey is true
                if(wizard.wizardHasKey != true){
                    int chestPostionX = mapX + keyColL[keySpot] * titleSize;
                    int chestPostionY = mapY + keyRowL[keySpot] * titleSize;

                    DrawTexturePro(chest, {0,0,(float)chest.width, (float)chest.height},
                    {(float)chestPostionX, (float)chestPostionY, (float)titleSize, (float)titleSize}, {0,0}, 0, WHITE);

                }
                // Drawing wizard and enemy
                enemy.draw(enemyTexture, mapX, mapY, titleSize);
                wizard.draw(wizardTexture, mapX, mapY, titleSize);
                

                // Adding the timer to screen
                Color timeColor = GREEN;

                if(timeRemaining <= 15){
                    timeColor = RED;
                }
                else if(timeRemaining <= 23){
                    timeColor = GOLD;
                }

                // draw the time section
                DrawText(TextFormat("Time: %i", static_cast<int>(timeRemaining + 0.999f)), 570, 25, 25, timeColor);
            }
            else if(screen == 4){
                window.ClearBackground(Color{20, 15, 40, 255});
                DrawRectangleLinesEx({30, 30, 900, 480}, 4, GOLD);
                DrawRectangleLinesEx({40, 40, 880, 460}, 2, PURPLE);
                DrawText("YOU WIN!", 300, 100, 50, GOLD);
                DrawText("YOU COMPLETED ALL LEVELS!", 230, 190, 30, WHITE);
                DrawLine(150, 250, 810, 250, GOLD);
                DrawText("You found the keys and escaped the dungeon!", 180, 290, 25, LIGHTGRAY);
                DrawText("Press ENTER to return to the main menu", 235, 400, 22, GOLD);
        

            }
            else if(screen == 5){
                window.ClearBackground(Color{20, 10, 25, 255});
                DrawRectangleLinesEx({30, 30, 900, 480}, 4, RED);
                DrawRectangleLinesEx({40, 40, 880, 460}, 2, PURPLE);
                DrawText("GAME OVER", 320, 85, 55, RED);
                DrawLine(150, 165, 810, 165, RED);
                DrawText(loseReason.c_str(), 220, 210, 35, WHITE);
                DrawText("Press ENTER to return to the main menu", 230, 400, 22, RED);
                
            }
            else if(screen == 6){
                window.ClearBackground(Color{20, 15, 40, 255});
                DrawRectangleLinesEx({30, 30, 900, 480}, 4, GOLD);
                DrawRectangleLinesEx({40, 40, 880, 460}, 2, PURPLE);
                DrawText("ARE YOU SURE?", 300, 100, 50, GOLD);
    
                DrawText("Do you really want to leave the dungeon?", 190, 190, 25, WHITE);
                DrawLine(150, 250, 810, 250, GOLD);
                DrawText("[Y] YES, QUIT GAME", 310, 300, 30, RED);
                DrawText("[N] NO, GO BACK", 325, 355, 30, WHITE);
                DrawText("Choose Y or N on your Keyboard", 300, 440, 20, LIGHTGRAY);



            }
            else if(screen == 7){ // screen if layout files are not properly made
                window.ClearBackground(raylib::Color::Gray());
                DrawText("File Error in Layout's", 40, 160, 30, RED);
                DrawText("Look for missing content in Layout Files", 40, 210, 30, RED);
                DrawText("Press ENTER to go back to home meny", 40, 260, 30, RED);
            }
        }

        
        
        // MeasureEx() returns a Vector2 containing both width (.x) and height (.y)
        // raylib::Vector2 textDims = titleText.MeasureEx();
        // int titleX = (window.GetWidth() - textDims.x) / 2;
        // int titleY = (window.GetHeight() - textDims.y) / 2;

        // Invoke the Draw() method on the C++ Text object
        // titleText.Draw(titleX, titleY);
        


        window.EndDrawing();
    }
    UnloadTexture(wizardTexture);
    UnloadTexture(enemyTexture);
    UnloadTexture(floor);
    UnloadTexture(door);
    UnloadTexture(chest);
    UnloadTexture(wall);
    UnloadSound(chestSound);
    UnloadSound(doorSound);
    UnloadSound(loseSound);
    UnloadSound(winSound);
    
    CloseAudioDevice();
    
    
    return 0;
}
