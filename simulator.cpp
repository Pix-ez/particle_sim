#include "raylib.h"

#define HEIGHT 600
#define WIDTH 800
#define FPS 60

int main(void)
{
    InitWindow(WIDTH, HEIGHT, "particle simulator");
    SetTargetFPS(FPS);
    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(BLACK);
            //draw current fps
            DrawFPS(10, 10);
            
        EndDrawing();
    }

    CloseWindow();

    return 0;
}