#ifndef PLAYER_H
#define PLAYER_H

#include "card.h"

#define HAND_SIZE 8
#define INITIAL_HAND_SIZE 4
#define PLAYER_COUNT 4
#define PARTNER_INDEX 2

typedef struct {
    int id;
    char name[24];
    int is_human;
    Card hand[HAND_SIZE];
    int hand_count;
} Player;

void initialize_players(Player players[]);
void reset_player_hands(Player players[]);
void distribute_card(Player *player, Card card);
void remove_card_at(Player *player, int hand_index);
int find_card_index(const Player *player, Card card);
int hand_has_suit(const Player *player, Suit suit);

#endif
