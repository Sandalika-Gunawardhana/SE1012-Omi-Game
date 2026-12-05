#ifndef STRATEGY_H
#define STRATEGY_H

#include "player.h"

struct GameState;

int find_legal_move(Player *player, Suit leading_suit, Suit trump_suit);
int partner_strategy(Player *partner, const struct GameState *game);
int opponent_strategy(Player *opponent, const struct GameState *game);
Suit computer_select_trump(Player *player);

#endif
