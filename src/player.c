/*
 * Player and hand management implementation.
 */
#include "player.h"
#include <stdio.h>
#include <string.h>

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
        players[i].tricks_won = 0;
    }
}

void reset_player_hands(Player players[])
{
    for (int i = 0; i < PLAYER_COUNT; ++i) {
        players[i].hand_count = 0;
        players[i].tricks_won = 0;
        memset(players[i].hand, 0, sizeof(players[i].hand));
    }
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

int remove_card_by_value(Player *player, Card card)
{
    int index = find_card_index(player, card);
    if (index >= 0) {
        remove_card_at(player, index);
        return 1;
    }
    return 0;
}

int find_card_index(Player *player, Card card)
{
    for (int i = 0; i < player->hand_count; ++i) {
        if (same_card(player->hand[i], card))
            return i;
    }
    return -1;
}

int hand_has_suit(Player *player, Suit suit)
{
    for (int i = 0; i < player->hand_count; ++i) {
        if (player->hand[i].suit == suit)
            return 1;
    }
    return 0;
}

int find_lowest_card_of_suit(Player *player, Suit suit)
{
    int result = -1;
    for (int i = 0; i < player->hand_count; ++i) {
        if (player->hand[i].suit == suit &&
            (result == -1 || player->hand[i].rank < player->hand[result].rank))
            result = i;
    }
    return result;
}
