#pragma once
#include "Player.hpp"
#include "Bot.hpp"
#include "raylib.h"
#include "RandomEngine.hpp"

class Game
{
	static Game* instance;
	RandomEngine rng;
	Player player;
	Bot bot;

	Game()
		:
		player(Vector2{ (float)GetScreenWidth() * 0.28f, (float)GetScreenHeight() * 0.52f },
			   Vector2{ (float)GetScreenWidth() * 0.72f, (float)GetScreenHeight() * 0.52f }),
		rng(),
		bot(rng)
	{
		bot.SetOpponent(&player);
		player.SetOpponent(&bot);
		gameState = GameState::ShipPlacement;
	}
public:
	static Game& Get()
	{
		if (!instance)
			instance = new Game();
		return *instance;
	}

	void Update();

	void DrawFrame();

private:
	inline static constexpr std::array<int, 10> shipSizes
		= { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 };

	inline static constexpr Color kBackgroundColor = { 0, 121, 202, 255 };

	inline static constexpr float kBotTurnDelay = 0.5;

	enum GameState {
		ShipPlacement,
		GamePreparation,
		PlayerTurn,
		BotTurn,
		GameOver
	};
	GameState gameState;

	void ShipPlacementUpdate();
	void GamePreparationUpdate();
	void TurnUpdate(Actor& activeActor);
	void SwitchTurn();
	bool WaitForSeconds(float seconds);
	void GameOverUpdate();

	float elapsedSeconds{};
};

