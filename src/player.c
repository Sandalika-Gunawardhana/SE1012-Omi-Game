#include "player.h"
#include <stdio.h>

void initialize_players(Player players[])
{
    static const char *names[] =
        {"Human Player", "Computer Opponent 1",
         "Computer Partner", "Computer Opponent 2"};
    for (int i = 0; i < PLAYER_COUNT; ++i) {
        players[i].id = i;
        snprintf(players[i].name, sizeof(players[i].name), "%s", names[i]);
        players[i].is_human = (i == 0);
        players[i].hand_count = 0;
    }
}

void reset_player_hands(Player players[])
{
    for (int i = 0; i < PLAYER_COUNT; ++i)
        players[i].hand_count = 0;
}

void distribute_card(Player *player, Card card)
{
    if (player->hand_count < HAND_SIZE)
        player->hand[player->hand_count++] = card;
}

void remove_card_at(Player *player, int hand_index)
{
    if (hand_index < 0 || hand_index >= player->hand_count)
        return;
    for (int i = hand_index; i < player->hand_count - 1; ++i)
        player->hand[i] = player->hand[i + 1];
    --player->hand_count;
}

int find_card_index(const Player *player, Card card)
{
    for (int i = 0; i < player->hand_count; ++i) {
        if (same_card(player->hand[i], card))
            return i;
    }
    return -1;
}

int hand_has_suit(const Player *player, Suit suit)
{
    for (int i = 0; i < player->hand_count; ++i) {
        if (player->hand[i].suit == suit)
            return 1;
    }
    return 0;
}
