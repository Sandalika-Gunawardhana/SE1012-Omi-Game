#ifndef UI_H
#define UI_H

#include "game.h"
#include <stdio.h>

void clear_screen(void);
void print_separator(void);
void display_main_menu(void);
void display_game_rules(void);
void display_trick(const GameState *game);
void display_deal_result(const GameState *game, int trump_team,
                        int points_team1, int points_team2);
void display_match_result(const GameState *game, int winner);
int read_menu_choice(void);
/* Return 1 for a number, 0 for invalid input or -1 at end of input. */
int read_number(FILE *input, int minimum, int maximum, int *number);
void display_human_hand(const Player *player, Suit leading_suit);
int human_select_trump(Suit *trump);
int select_human_card(const Player *player, Suit leading_suit);

#endif
