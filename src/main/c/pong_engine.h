#ifndef PONG_ENGINE_H
#define PONG_ENGINE_H

typedef struct {
    float ball_x;
    float ball_y;
    float ball_dx;
    float ball_dy;
    float pad1_y;
    float pad2_y;
    int score1;
    int score2;
    int width;
    int height;
} GameState;

void update_physics(GameState* state);

#endif
