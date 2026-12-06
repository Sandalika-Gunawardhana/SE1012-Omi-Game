#include "card.h"
#include <stdlib.h>

const char *card_suit_name(Suit suit)
{
    static const char *names[] = {"Clubs", "Diamonds", "Hearts", "Spades"};
    if (suit < SUIT_CLUBS || suit >= SUIT_COUNT)
        return "Unknown";
    return names[suit];
}

const char *card_rank_name(Rank rank)
{
    static const char *names[] = {"7", "8", "9", "10", "J", "Q", "K", "A"};
    if (rank < RANK_7 || rank >= RANK_COUNT)
        return "?";
    return names[rank];
}

void card_init(Card *card, Suit suit, Rank rank)
{
    card->suit = suit;
    card->rank = rank;
}

void initialize_deck(Card deck[], int deck_size)
{
    int index = 0;
    for (int suit = 0; suit < SUIT_COUNT && index < deck_size; ++suit) {
        for (int rank = 0; rank < RANK_COUNT && index < deck_size; ++rank) {
            card_init(&deck[index], (Suit)suit, (Rank)rank);
            ++index;
        }
    }
}

void shuffle_deck(Card deck[], int deck_size)
{
    /* Fisher–Yates picks a card from the part of the deck still being shuffled. */
    for (int i = deck_size - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        Card temporary = deck[i];
        deck[i] = deck[j];
        deck[j] = temporary;
    }
}

int same_card(Card a, Card b)
{
    return a.suit == b.suit && a.rank == b.rank;
}

/* The current winner already follows the lead or is a trump. */
int card_beats(Card candidate, Card winner, Suit trump)
{
    if (candidate.suit == winner.suit)
        return candidate.rank > winner.rank;
    return candidate.suit == trump;
}
