/*
 * Partner card file and reusable append-only game log handling.
 */
#include "file_handler.h"
#include <stdio.h>

int reset_partner_card_file(void)
{
    FILE *file = fopen(PARTNER_FILE, "w");
    if (file == NULL)
        return 0;
    fclose(file);
    return 1;
}

int save_partner_cards(const Card cards[], int card_count)
{
    FILE *file = fopen(PARTNER_FILE, "w");
    if (file == NULL)
        return 0;
    for (int i = 0; i < card_count; ++i)
        fprintf(file, "%d %d\n", (int)cards[i].suit, (int)cards[i].rank);
    fclose(file);
    return 1;
}

int read_partner_cards(Card cards[], int *card_count)
{
    FILE *file = fopen(PARTNER_FILE, "r");
    if (file == NULL)
        return 0;
    *card_count = 0;
    int suit, rank;
    while (*card_count < HAND_SIZE &&
           fscanf(file, "%d %d", &suit, &rank) == 2) {
        if (suit < SUIT_CLUBS || suit >= SUIT_COUNT ||
            rank < RANK_7 || rank >= RANK_COUNT) {
            fclose(file);
            return 0;
        }
        card_init(&cards[*card_count], (Suit)suit, (Rank)rank);
        ++(*card_count);
    }
    fclose(file);
    return 1;
}

int update_partner_card_file(Player *partner)
{
    return save_partner_cards(partner->hand, partner->hand_count);
}

int remove_partner_card_from_file(Card card)
{
    Card cards[HAND_SIZE];
    int count = 0;
    if (!read_partner_cards(cards, &count))
        return 0;
    FILE *file = fopen(PARTNER_FILE, "w");
    if (file == NULL)
        return 0;
    int removed = 0;
    for (int i = 0; i < count; ++i) {
        if (!removed && same_card(cards[i], card))
            removed = 1;
        else
            fprintf(file, "%d %d\n", (int)cards[i].suit, (int)cards[i].rank);
    }
    fclose(file);
    return removed;
}

int append_game_log(const char *message)
{
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL)
        return 0;
    fprintf(file, "%s\n", message);
    fclose(file);
    return 1;
}
