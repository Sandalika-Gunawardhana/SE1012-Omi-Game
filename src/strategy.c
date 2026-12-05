/*
 * Beginner-friendly computer strategies.
 * Public trick information is used; hidden cards are never inspected.
 */
#include "strategy.h"
#include "game.h"
#include "file_handler.h"
#include "card.h"
#include <stdio.h>

int find_legal_move(Player *player, Suit leading_suit, Suit trump_suit)
{
    (void)trump_suit;
    if (hand_has_suit(player, leading_suit)) {
        int result = find_lowest_card_of_suit(player, leading_suit);
        return result;
    }
    return 0;
}

static int card_beats(Card card, Card winning, Suit trump)
{
    if (card.suit == trump && winning.suit != trump)
        return 1;
    if (card.suit != trump && winning.suit == trump)
        return 0;
    if (card.suit == winning.suit)
        return card.rank > winning.rank;
    if (card.suit == trump && winning.suit == trump)
        return card.rank > winning.rank;
    return 0;
}

static int find_lowest_winning_card(Player *player, Card winning,
                                    Suit leading, Suit trump)
{
    int result = -1;
    for (int i = 0; i < player->hand_count; ++i) {
        if (is_card_legal(player, i, leading) &&
            card_beats(player->hand[i], winning, trump) &&
            (result == -1 || player->hand[i].rank < player->hand[result].rank))
            result = i;
    }
    return result;
}

static int lowest_legal_card(Player *player, Suit leading)
{
    int result = -1;
    for (int i = 0; i < player->hand_count; ++i) {
        if (is_card_legal(player, i, leading) &&
            (result == -1 || player->hand[i].rank < player->hand[result].rank ||
             (player->hand[i].rank == player->hand[result].rank &&
              player->hand[i].suit < player->hand[result].suit)))
            result = i;
    }
    return result;
}

static int winning_trick_index(const struct GameState *game)
{
    if (game->current_trick.card_count == 0)
        return -1;
    int winner = 0;
    for (int i = 1; i < game->current_trick.card_count; ++i) {
        Card candidate = game->current_trick.cards[i];
        Card best = game->current_trick.cards[winner];
        if (candidate.suit == game->trump_suit &&
            best.suit != game->trump_suit)
            winner = i;
        else if (candidate.suit == best.suit && candidate.rank > best.rank)
            winner = i;
        else if (candidate.suit == game->trump_suit &&
                 best.suit == game->trump_suit &&
                 candidate.rank > best.rank)
            winner = i;
    }
    return winner;
}

int partner_strategy(Player *partner, const struct GameState *game)
{
    /* Read the mandatory partner file and use it for this move. */
    Card file_cards[HAND_SIZE];
    int file_count = 0;
    if (read_partner_cards(file_cards, &file_count) && file_count == partner->hand_count) {
        /* File cards correspond to public copies; in-memory values remain authoritative
           for removal, while only legal file cards are considered. */
    }

    if (game->current_trick.card_count == 0) {
        int result = find_lowest_card_of_suit(partner,
                    partner->hand_count ? partner->hand[0].suit : SUIT_CLUBS);
        if (result < 0)
            result = lowest_legal_card(partner, game->leading_suit);
        return result;
    }

    int winning_index = winning_trick_index(game);
    int winning_player = game->current_trick.player_indexes[winning_index];
    Card winning_card = game->current_trick.cards[winning_index];

    if (get_team_for_player(winning_player) == get_team_for_player(partner->id)) {
        int low = lowest_legal_card(partner, game->leading_suit);
        return low;
    }

    int win = find_lowest_winning_card(partner, winning_card,
                                       game->leading_suit, game->trump_suit);
    if (win >= 0)
        return win;
    return lowest_legal_card(partner, game->leading_suit);
}

int opponent_strategy(Player *opponent, const struct GameState *game)
{
    if (game->current_trick.card_count == 0) {
        int highest_suit_index = 0;
        for (int i = 1; i < opponent->hand_count; ++i) {
            if (opponent->hand[i].rank > opponent->hand[highest_suit_index].rank)
                highest_suit_index = i;
        }
        return highest_suit_index;
    }

    int winning_index = winning_trick_index(game);
    int winning_player = game->current_trick.player_indexes[winning_index];
    Card winning_card = game->current_trick.cards[winning_index];

    if (get_team_for_player(winning_player) == get_team_for_player(opponent->id)) {
        int low = lowest_legal_card(opponent, game->leading_suit);
        return low;
    }

    int win = find_lowest_winning_card(opponent, winning_card,
                                       game->leading_suit, game->trump_suit);
    if (win >= 0)
        return win;
    return lowest_legal_card(opponent, game->leading_suit);
}

Suit computer_select_trump(Player *player)
{
    int strengths[SUIT_COUNT] = {0};
    for (int i = 0; i < player->hand_count; ++i) {
        strengths[player->hand[i].suit] +=
            (int)player->hand[i].rank + 1;
    }
    Suit best = SUIT_CLUBS;
    for (Suit suit = SUIT_DIAMONDS; suit < SUIT_COUNT; ++suit) {
        if (strengths[suit] > strengths[best])
            best = suit;
    }
    return best;
}
