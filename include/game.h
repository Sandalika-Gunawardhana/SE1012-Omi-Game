#ifndef GAME_H
#define GAME_H

#include "player.h"

#define DEALS_PER_MATCH 8
#define MATCH_TARGET 10

typedef struct {
    Card cards[PLAYER_COUNT];
    int player_indexes[PLAYER_COUNT];
    int card_count;
} Trick;

typedef struct GameState {
    Player players[PLAYER_COUNT];
    Card deck[32];
    Trick current_trick;
    Suit trump_suit;
    Suit leading_suit;
    int trump_selector;
    int trick_leader;
    int team_tricks[2];
    int team_scores[2];
    int deal_number;
    int special_scoring;
    int match_over;
    int match_winner;
} GameState;

void init_game(GameState *game);
void reset_deal(GameState *game);
void distribute_initial_four(GameState *game);
void distribute_remaining_four(GameState *game);
int distribute_card_from_deck(GameState *game);
void start_trick(GameState *game, int leader);
int determine_trick_winner(const GameState *game);
int calculate_deal_points(const GameState *game, int team_tricks[2],
                          int trump_team);
void update_match_scores(GameState *game, int trump_team);
int check_match_winner(const GameState *game);
int is_card_legal(Player *player, int hand_index, Suit leading_suit);
int select_human_card(Player *player, Suit leading_suit, Suit trump_suit);
int deal_manager(GameState *game);
int manage_trick(GameState *game, int leader);
int get_next_player(int player_index);
int get_team_for_player(int player_index);
int human_select_trump(Suit *trump);
Suit computer_select_trump(Player *player);
void display_human_hand(const Player *player);

#endif
