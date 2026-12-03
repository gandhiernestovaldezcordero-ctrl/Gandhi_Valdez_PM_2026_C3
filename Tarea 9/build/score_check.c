#include <stdio.h>
#include "game.h"
int main(void) {
    GameState g;
    game_init(&g,80,22);
    g.score_right=4; g.ball_x=1; g.ball_y=2; g.ball_dx=-1; g.ball_dy=0; game_step(&g);
    if (!g.game_over || g.winner!=PLAYER_RIGHT || g.score_right!=5 || g.ball_x!=40) return 1;
    game_step(&g);
    if (g.score_right!=5) return 2;
    game_init(&g,80,22);
    g.ball_x=1; g.ball_y=2; g.ball_dx=-1; g.ball_dy=0; game_step(&g);
    if (g.score_right!=1 || g.game_over || g.ball_x!=40) return 3;
    g.score_left=4; g.ball_x=78; g.ball_y=2; g.ball_dx=1; g.ball_dy=0; game_step(&g);
    if (!g.game_over || g.winner!=PLAYER_LEFT || g.score_left!=5) return 4;
    puts("Serve reset and five-point winner checks passed.");
    return 0;
}
