#include <stdio.h>
#include "game.h"
int main(void) {
    GameState g;
    int i;
    game_init(&g,80,23);
    g.paddle_left_y=1;
    g.paddle_right_y=1;
    for (i=0; i<5000 && !g.game_over; ++i) game_step(&g);
    if (!g.game_over || (g.score_left != GAME_TARGET_SCORE && g.score_right != GAME_TARGET_SCORE)) return 1;
    printf("Simulated match ended %d:%d after %d ticks.\n",g.score_left,g.score_right,i);
    return 0;
}
