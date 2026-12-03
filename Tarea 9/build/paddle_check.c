#include <stdio.h>
#include "game.h"

int main(void)
{
    GameState game;
    int i;
    game_init(&game, 80, 22);
    game_move_paddle(&game, PLAYER_LEFT, -1);
    if (game.paddle_left_y != 8) return 1;
    game_move_paddle(&game, PLAYER_RIGHT, 1);
    if (game.paddle_right_y != 10) return 2;
    for (i = 0; i < 100; ++i) game_move_paddle(&game, PLAYER_LEFT, -1);
    if (game.paddle_left_y != 1) return 3;
    for (i = 0; i < 100; ++i) game_move_paddle(&game, PLAYER_RIGHT, 1);
    if (game.paddle_right_y != game.height - GAME_PADDLE_HEIGHT - 1) return 4;
    puts("Paddle movement and boundary checks passed.");
    return 0;
}
