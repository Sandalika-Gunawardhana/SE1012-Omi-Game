#include "strategy.h"
#include "file_handler.h"

/* Save strong cards for later if a teammate is already winning. */
static int choose_following_card(const Player *player, const GameState *game)
{
    int winning_index = winning_card_index(game);
    int winner = game->current_trick.player_indexes[winning_index];
    Card winning_card = game->current_trick.cards[winning_index];

    int teammate_winning = get_team_for_player(winner) ==
                           get_team_for_player(player->id);
    int lowest = -1;
    int lowest_winner = -1;
    for (int i = 0; i < player->hand_count; ++i) {
        if (!is_card_legal(player, i, game->leading_suit))
            continue;
        Card card = player->hand[i];
        if (lowest < 0 || card.rank < player->hand[lowest].rank)
            lowest = i;
        if (!teammate_winning && card_beats(card, winning_card, game->trump_suit) &&
            (lowest_winner < 0 || card.rank < player->hand[lowest_winner].rank))
            lowest_winner = i;
    }
    return lowest_winner >= 0 ? lowest_winner : lowest;
}

int partner_strategy(const Player *partner, const GameState *game)
{
    Player from_file = *partner;
    if (!read_partner_cards(from_file.hand, &from_file.hand_count) ||
        from_file.hand_count != partner->hand_count || from_file.hand_count == 0)
        return -1;

    /* Check the file against the deal, then choose using the file's cards. */
    for (int i = 0; i < from_file.hand_count; ++i) {
        if (find_card_index(partner, from_file.hand[i]) < 0)
            return -1;
    }

    int choice = 0;
    if (game->current_trick.card_count == 0) {
        for (int i = 1; i < from_file.hand_count; ++i) {
            if (from_file.hand[i].suit == from_file.hand[0].suit &&
                from_file.hand[i].rank < from_file.hand[choice].rank)
                choice = i;
        }
    } else {
        choice = choose_following_card(&from_file, game);
    }
    return choice < 0 ? -1 : find_card_index(partner, from_file.hand[choice]);
}

int opponent_strategy(const Player *opponent, const GameState *game)
{
    if (opponent->hand_count == 0)
        return -1;
    if (game->current_trick.card_count > 0)
        return choose_following_card(opponent, game);

    int highest = 0;
    for (int i = 1; i < opponent->hand_count; ++i) {
        if (opponent->hand[i].rank > opponent->hand[highest].rank)
            highest = i;
    }
    return highest;
}

Suit computer_select_trump(const Player *player)
{
    int strengths[SUIT_COUNT] = {0};
    for (int i = 0; i < player->hand_count; ++i)
        strengths[player->hand[i].suit] += player->hand[i].rank + 1;

    Suit best = SUIT_CLUBS;
    for (Suit suit = SUIT_DIAMONDS; suit < SUIT_COUNT; ++suit) {
        if (strengths[suit] > strengths[best])
            best = suit;
    }
    return best;
}
