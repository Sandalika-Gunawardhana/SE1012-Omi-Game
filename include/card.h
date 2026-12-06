#ifndef CARD_H
#define CARD_H

typedef enum {
    SUIT_CLUBS,
    SUIT_DIAMONDS,
    SUIT_HEARTS,
    SUIT_SPADES,
    SUIT_COUNT
} Suit;

typedef enum {
    RANK_7,
    RANK_8,
    RANK_9,
    RANK_10,
    RANK_J,
    RANK_Q,
    RANK_K,
    RANK_A,
    RANK_COUNT
} Rank;

#define DECK_SIZE (SUIT_COUNT * RANK_COUNT)

typedef struct {
    Suit suit;
    Rank rank;
} Card;

const char *card_suit_name(Suit suit);
const char *card_rank_name(Rank rank);
void card_init(Card *card, Suit suit, Rank rank);
void initialize_deck(Card deck[], int deck_size);
void shuffle_deck(Card deck[], int deck_size);
int same_card(Card a, Card b);
int card_beats(Card candidate, Card winner, Suit trump);

#endif
