#include "Game.hpp"

#define TEST_RUN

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
		PlayerTurnUpdate();
		break;
	case BotTurn:
		BotTurnUpdate();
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

void Game::PlayerTurnUpdate()
{
	auto turnResult = player.TakeTurn();
	switch (turnResult) {
	case Grid::Hit:
		// do something
		return;
	case Grid::Missed:
		gameState = BotTurn;
		return;
	case Grid::SunkLastShip:
		// do something
		return;
	}
}

void Game::BotTurnUpdate()
{
	auto turnResult = bot.TakeTurn();
	switch (turnResult) {
	case Grid::Hit:
		// do something
		return;
	case Grid::Missed:
		gameState = PlayerTurn;
		return;
	case Grid::SunkLastShip:
		// do something
		return;
	}
}
