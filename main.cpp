#include <raylib.h>
#include "Game.hpp"

//#define PLATFORM_WEB

#if defined(PLATFORM_WEB)
#include <emscripten/emscripten.h>
#endif

static constexpr int SCREEN_WIDTH = 900;
static constexpr int SCREEN_HEIGHT = 600;

void UpdateDrawFrame(void);

int main()
{
	SetConfigFlags(FLAG_VSYNC_HINT);

	InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "BattleShip");

#if defined(PLATFORM_WEB)
	emscripten_set_main_loop(UpdateDrawFrameWrapper, 0, 1);
#else
	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		UpdateDrawFrame();
	}
#endif

	CloseWindow();

	return 0;
}

void UpdateDrawFrame(void)
{
	Game::Get().Update();
	Game::Get().DrawFrame();
}