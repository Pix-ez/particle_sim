#include "raylib.h"
#include  <cstdio>


#define HEIGHT 600
#define WIDTH 800
#define FPS 60

typedef struct {
    float x, y, vx, vy, r;
} Particle;

void DrawParticle(Particle *p){
    DrawCircle(p->x, p->y, p->r, WHITE);
}

void UpdateParticle(Particle *p){
    p->x += p->vx;
    p->y += p->vy;
    
    //check collision
    if(p->y-p->r > HEIGHT) //for bottom 
    {
        printf("hit bottom \n");
        // p->vx = -p->vx;
        p->vy = -p->vy;
    } 
    else if(p->y+p->r < 0 ) //for top 
    {
        printf("hit top \n");
        p->vy = -p->vy;
    
    } 
    else if(p->x+p->r < 0) //for left 
    {
        printf("hit left \n");
        p->vx = -p->vx;
        
    } 
    else if(p->x-p->r > HEIGHT) //for right 
    {
        printf("hit right \n");
        p->vx = -p->vx;
    } 
}

int main(void)
{
    InitWindow(WIDTH, HEIGHT, "particle simulator");
    SetTargetFPS(FPS);

    Particle particle = Particle{0, 100, 2, 4, 20};
    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(BLACK);
            //draw current fps
            DrawFPS(10, 10);

            //test particle
            DrawParticle(&particle);
            
            UpdateParticle(&particle);
            
            
        EndDrawing();
    }

    CloseWindow();

    return 0;
}