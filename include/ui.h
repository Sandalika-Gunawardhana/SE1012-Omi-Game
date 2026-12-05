#ifndef UI_H
#define UI_H

#include "game.h"

void clear_screen(void);
void print_separator(void);
void display_main_menu(void);
void display_game_rules(void);
void display_trick(const GameState *game);
void display_deal_result(const GameState *game, int trump_team,
                        int points_team1, int points_team2);
void display_match_result(const GameState *game);
int read_menu_choice(void);
void print_timestamped_match_start(void);

#endif
