#include "raylib.h"
#include  <cstdio>
#include <cstdlib>

#define HEIGHT 600
#define WIDTH 800
#define FPS 60
#define MAX_Particles 10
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
    if(p->y + p->r > HEIGHT) //for bottom 
    {
        // printf("hit bottom \n");
        // p->vx = -p->vx;
        p->vy = -p->vy;
    } 
    else if(p->y - p->r < 0 ) //for top 
    {
        // printf("hit top \n");
        p->vy = -p->vy;
    
    } 
    else if(p->x - p->r < 0) //for left 
    {
        // printf("hit left \n");
        p->vx = -p->vx;
        
    } 
    else if(p->x + p->r > WIDTH) //for right 
    {
        // printf("hit right \n");
        p->vx = -p->vx;
    } 


    //check self collision
    
}

int main(void)
{
    InitWindow(WIDTH, HEIGHT, "particle simulator");
    SetTargetFPS(FPS);
    
    // Particle particle = Particle{0, 100, 2, 4, 20};

    Particle *particles = (Particle*)malloc(sizeof(Particle) * MAX_Particles);

    //push particles with radom position and velocity
    for(int i=0; i<MAX_Particles; i++){
        // float radius 20
        particles[i].x = GetRandomValue(0, WIDTH - 50);
        particles[i].y = GetRandomValue(0, HEIGHT - 50);
        particles[i].vx = GetRandomValue(-5, 5);
        particles[i].vy = GetRandomValue(-5, 5);
        particles[i].r = 20; //GetRandomValue(5, 20);
    }
    while (!WindowShouldClose())
    {
        BeginDrawing();
            ClearBackground(BLACK);
            //draw current fps
            DrawFPS(10, 10);

            //test particle
            
            // DrawParticle(&particle);
            
            // UpdateParticle(&particle);
            
            for(int i=0; i<MAX_Particles; i++){
                DrawParticle(&particles[i]);
                UpdateParticle(&particles[i]);
            }
            
        EndDrawing();
    }

    CloseWindow();

    return 0;
}