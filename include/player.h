#ifndef PLAYER_H
#define PLAYER_H

#include "card.h"

#define HAND_SIZE 8
#define INITIAL_HAND_SIZE 4
#define PLAYER_COUNT 4

typedef struct {
    int id;
    char name[24];
    int is_human;
    Card hand[HAND_SIZE];
    int hand_count;
    int tricks_won;
} Player;

void initialize_players(Player players[]);
void reset_player_hands(Player players[]);
void distribute_card(Player *player, Card card);
void remove_card_at(Player *player, int hand_index);
int remove_card_by_value(Player *player, Card card);
int find_card_index(Player *player, Card card);
int hand_has_suit(Player *player, Suit suit);
int find_lowest_card_of_suit(Player *player, Suit suit);

#endif
