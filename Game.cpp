#include "Game.hpp"

#define TEST_RUN

#ifdef TEST_RUN
#include <iostream>
#endif // TEST_RUN

Game* Game::instance = nullptr;

void Game::Update()
{
	switch (gameState) {
	case ShipPlacement:
		ShipPlacementUpdate();
		break;
	case GamePreparation:
		GamePreparationUpdate();
		break;
	case PlayerTurn:
		TurnUpdate(player);
		break;
	case BotTurn:
		while (!WaitForSeconds(BotTurnDelay))
			return;
		elapsedSeconds = 0.0;
		TurnUpdate(bot);
		break;
	case GameOver:
		GameOverUpdate();
		break;
	}
}

void Game::DrawFrame()
{
	BeginDrawing();

	ClearBackground(SKYBLUE);

	player.Draw();

	EndDrawing();
}

void Game::ShipPlacementUpdate()
{
	bool shipPlacementDone = player.UpdateShipPlacement(shipSizes);
	if (shipPlacementDone)
	{
		bot.ShipPlacement(shipSizes);
		gameState = GamePreparation;
		/*bool isPlayerTurn = rng.GetRandBool();
		if (isPlayerTurn)
			gameState = PlayerTurn;
		else
			gameState = BotTurn;
		std::cout << isPlayerTurn;*/
	}
}

void Game::GamePreparationUpdate()
{
	bool isPlayerTurn = rng.GetRandBool();
	if (isPlayerTurn)
		gameState = PlayerTurn;
	else
		gameState = BotTurn;
#ifdef TEST_RUN
	gameState = PlayerTurn;
#endif // TEST_RUN

	std::cout << isPlayerTurn;
}

void Game::TurnUpdate(Actor& activeActor)
{
	auto turnResult = activeActor.TakeTurn();
	switch (turnResult) {
	case Grid::Hit:
		// do something
		return;
	case Grid::Missed:
		SwitchTurn();
		return;
	case Grid::SunkLastShip:
#ifdef TEST_RUN
		std::cout << (gameState == PlayerTurn? "Player wins" : "Bot wins");
#endif // TEST_RUN
		gameState = GameOver;
		return;
	}
}

void Game::SwitchTurn()
{
	if (gameState == PlayerTurn)
		gameState = BotTurn;
	else
		gameState = PlayerTurn;
}

bool Game::WaitForSeconds(float seconds)
{
	elapsedSeconds += GetFrameTime();
	return elapsedSeconds >= seconds;
}

void Game::GameOverUpdate()
{

}
