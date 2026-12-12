#include "game.hpp"
#include "common.hpp"

void Game_Init(Game *game)
{
    *game = Game();
    game->running = true;
    game->state = Menu;
}

void Game_Update(Game *game)
{
    game->score++;
}