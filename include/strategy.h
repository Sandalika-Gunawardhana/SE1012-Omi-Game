#ifndef STRATEGY_H
#define STRATEGY_H

#include "game.h"

int partner_strategy(const Player *partner, const GameState *game);
int opponent_strategy(const Player *opponent, const GameState *game);
Suit computer_select_trump(const Player *player);

#endif
