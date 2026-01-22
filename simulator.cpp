#include "raylib.h"
#include  <cstdio>
#include <cstdlib>
#include <cmath>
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

}

void DrawParticles(Particle *particles){
    for(int i=0; i<MAX_Particles; i++){
        DrawParticle(&particles[i]);
    }
}

void UpdateParticles(Particle *particles){
    for(int i=0; i<MAX_Particles; i++){
        UpdateParticle(&particles[i]);
    }
//check colision with other particles
    //theory =  when distance between two particles is less than sum of their radius
    // for(int i=0; i<MAX_Particles; i++){
    //     Particle *p2 = &particles[i];
    //     if(p != p2){ //avoid self collision
    //         float dx = p2->x - p->x;
    //         float dy = p2->y - p->y;
    //         float distance = sqrt(dx * dx + dy * dy);
    //         if(distance < p->r + p2->r){
    //             //collision detected
    //             // printf("collision detected \n");
    //             //simple response: reverse velocity
    //             p->vx = -p->vx;
    //             p->vy = -p->vy;
    //         }
    //     }
    // }
    //check collision between particles
    for (int i = 0; i < MAX_Particles; i++) {
        Particle *p1 = &particles[i];

        for (int j = i + 1; j < MAX_Particles; j++) {
            Particle *p2 = &particles[j];

            float dx = p2->x - p1->x;
            float dy = p2->y - p1->y;
            float dist2 = dx*dx + dy*dy;
            float minDist = p1->r + p2->r;

            if (dist2 < minDist * minDist) {
                // velocity swap (still naive, but stable)
                float temp_vx = p1->vx;
                float temp_vy = p1->vy;
                p1->vx = p2->vx;
                p1->vy = p2->vy;
                p2->vx = temp_vx;
                p2->vy = temp_vy;
            }
        }
}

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
            
            DrawParticles(particles);
            UpdateParticles(particles);
            
        EndDrawing();
    }

    CloseWindow();

    return 0;
}