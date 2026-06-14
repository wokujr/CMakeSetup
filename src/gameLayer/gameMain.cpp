#include "gameMain.h"

#include <raylib.h>


namespace gameMain 
{

    GameData gameData;

    bool InitGame()
    {

        return true;
    }

    bool UpdateGame()
    {
        Color color;
        color.r = 255;
        color.g = 0;
        color.b = 100;
        color.a = 255;

        if (IsKeyDown(KEY_A)) { gameData.positionX -= 1; }
        if (IsKeyDown(KEY_D)) { gameData.positionX += 1; }
        if (IsKeyDown(KEY_S)) { gameData.positionY += 1; }
        if (IsKeyDown(KEY_W)) { gameData.positionY -= 1; }

        DrawRectangle(gameData.positionX, gameData.positionY, 30, 30, color);

        return true;
    }

    void CloseGame()
    {
        
    }
}

