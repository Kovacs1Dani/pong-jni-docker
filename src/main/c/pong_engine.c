#include "pong_engine.h"

void update_physics(GameState* state) {
    // 1. Apply velocity
    state->ball_x += state->ball_dx;
    state->ball_y += state->ball_dy;

    // 2. Top and Bottom Wall Collisions (Account for 10px ball height)
    if (state->ball_y <= 0 || state->ball_y >= state->height - 10) {
        state->ball_dy = -state->ball_dy; 
    }

    // 3. Left Paddle Collision
    if (state->ball_x <= 20 && state->ball_x >= 10 && 
        state->ball_y >= state->pad1_y && state->ball_y <= state->pad1_y + 50) {
        
        state->ball_x = 21; // PUSH IT OUT so it doesn't get stuck
        state->ball_dx = -state->ball_dx; 
    }

    // 4. Right Paddle Collision
    if (state->ball_x >= state->width - 20 && state->ball_x <= state->width - 10 && 
        state->ball_y >= state->pad2_y && state->ball_y <= state->pad2_y + 50) {
        
        state->ball_x = state->width - 21; // PUSH IT OUT
        state->ball_dx = -state->ball_dx; 
    }

    // 5. AI Logic for Player 2 (Right Paddle)
    float ai_speed = 1.9f;
    float paddle_center = state->pad2_y + 25.0f;
    
    // Only move if the ball is moving towards the AI
    if (state->ball_dx > 0) {
        if (state->ball_y < paddle_center) state->pad2_y -= ai_speed;
        if (state->ball_y > paddle_center) state->pad2_y += ai_speed;
    }
    
    // Keep AI paddle on the screen
    if (state->pad2_y < 0) state->pad2_y = 0;
    if (state->pad2_y > state->height - 50) state->pad2_y = state->height - 50;

    // 6. Scoring
    if (state->ball_x < 0) {
        state->score2++;
        state->ball_x = state->width / 2.0f;
        state->ball_y = state->height / 2.0f;
        state->ball_dx = 3.0f; // Reset to a slower speed, serve to AI
    } else if (state->ball_x > state->width) {
        state->score1++;
        state->ball_x = state->width / 2.0f;
        state->ball_y = state->height / 2.0f;
        state->ball_dx = -3.0f; // Reset to a slower speed, serve to Player
    }
}
