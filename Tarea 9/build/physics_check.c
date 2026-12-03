#include <stdio.h>
#include "game.h"
int main(void) {
    GameState g;
    game_init(&g, 80, 22);
    g.ball_x=20; g.ball_y=1; g.ball_dx=1; g.ball_dy=-1; game_step(&g);
    if (g.ball_y!=2 || g.ball_dy!=1) return 1;
    g.ball_x=3; g.ball_y=g.paddle_left_y+1; g.ball_dx=-1; g.ball_dy=0; game_step(&g);
    if (g.ball_dx!=1 || g.score_left || g.score_right) return 2;
    g.ball_x=1; g.ball_y=2; g.ball_dx=-1; g.ball_dy=0; game_step(&g);
    if (g.score_right!=1 || g.ball_x!=40) return 3;
    g.ball_x=78; g.ball_y=2; g.ball_dx=1; g.ball_dy=0; game_step(&g);
    if (g.score_left!=1 || g.ball_x!=40) return 4;
    puts("Wall and paddle rebound, scoring and reset checks passed.");
    return 0;
}
