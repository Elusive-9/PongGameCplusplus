#include "main.h"

int main() {
    GameLogic Game;

    float x_dim_offset = (WINDOW_HEIGHT - OBJECT_HEIGHT) / 2.0f;
    float y_dim_offset = x_dim_offset + OBJECT_HEIGHT;

    GameObject figuresList[3] = {
        GameObject(PLATFORM, Vector2D{ OFFSET_FROM_SCREEN_X, x_dim_offset }, Vector2D{ OFFSET_FROM_SCREEN_X * 2.0f, y_dim_offset }, 
            al_map_rgb(150, 150, 220)),
        GameObject(PLATFORM, Vector2D{ WINDOW_WIDTH - OFFSET_FROM_SCREEN_X * 2, x_dim_offset }, Vector2D{ WINDOW_WIDTH - OFFSET_FROM_SCREEN_X, 
            y_dim_offset }, al_map_rgb(220, 150, 150)),
        GameObject(BALL, Vector2D{ WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f }, Vector2D{ 10.0f, 0.0f }, al_map_rgb(150, 250, 150))
    };

    Game.RenderLoop(figuresList, 3);

	return 0;
}