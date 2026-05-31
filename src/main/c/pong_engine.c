#include "pong_engine.h"

void update_physics(GameState* state) {
    
    state->ball_x += state->ball_dx;
    state->ball_y += state->ball_dy;

    if (state->ball_y <= 0 || state->ball_y >= state->height) {
        state->ball_dy = -state->ball_dy;
    }

    if (state->ball_x <= 20 &&
        state->ball_x >= 10 && 
        state->ball_y >= state->pad1_y && 
        state->ball_y <= state->pad1_y + 50) {

        state->ball_dx = -state->ball_dx;
    }

    if (state->ball_x >= state->width - 20 &&
        state->ball_x <= state->width - 10 &&
        state->ball_y >= state->pad2_y &&
        state->ball_y <= state->pad2_y + 50) {

        state->ball_dx = -state->ball_dx;
    }

    if (state->ball_dx < 0) {
        state->score2++;
        state->ball_x = state->width / 2.0f;
        state->ball_y = state->height / 2.0f;
    } else if (state->ball_x > state->width) {
        state->score1++;
        state->ball_x = state->width / 2.0f;
        state->ball_y = state->height / 2.0f;
    }
}
