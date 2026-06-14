#pragma once

struct GameData
{
	float positionX = 50;
	float positionY = 50;

	GameData() {};
};

namespace gameMain 
{
	bool InitGame();

	bool UpdateGame();

	void CloseGame();
}
