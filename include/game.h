#ifndef GAME_H
#define GAME_H

#include "player.h"

#define DEAL_INPUT_ENDED (-1)
#define DEAL_ERROR (-2)
#define MATCH_TARGET 10

typedef struct {
    Card cards[PLAYER_COUNT];
    int player_indexes[PLAYER_COUNT];
    int card_count;
} Trick;

typedef struct GameState {
    Player players[PLAYER_COUNT];
    Card deck[DECK_SIZE];
    Trick current_trick;
    Suit trump_suit;
    Suit leading_suit; /* SUIT_COUNT before the first card. */
    int trump_selector;
    int team_tricks[2];
    int team_scores[2];
    int deal_number;
    int special_scoring;
} GameState;

void init_game(GameState *game);
void reset_deal(GameState *game);
void distribute_initial_four(GameState *game);
void distribute_remaining_four(GameState *game);
/* Find the winning position in the trick, then map it to the player. */
int winning_card_index(const GameState *game);
int determine_trick_winner(const GameState *game);
void update_match_scores(GameState *game, int trump_team);
int check_match_winner(const GameState *game);
int is_card_legal(const Player *player, int hand_index, Suit leading_suit);
/* Deal and trick functions return a negative status if play stops early. */
int deal_manager(GameState *game);
int manage_trick(GameState *game, int leader);
int get_next_player(int player_index);
int get_team_for_player(int player_index);

#endif
