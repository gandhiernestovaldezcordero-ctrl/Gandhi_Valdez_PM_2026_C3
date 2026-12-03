#include <stdio.h>
#include "game.h"
int main(void) {
    GameState g;
    game_init(&g, 80, 22);
    g.ball_x=76; g.ball_y=g.paddle_right_y+1; g.ball_dx=1; g.ball_dy=0; game_step(&g);
    if (g.ball_dx!=-1 || g.score_left || g.score_right) return 1;
    puts("Right paddle rebound check passed.");
    return 0;
}
