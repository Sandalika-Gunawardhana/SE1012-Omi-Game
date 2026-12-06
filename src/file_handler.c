#define _POSIX_C_SOURCE 200809L

#include "file_handler.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int save_partner_cards(const Card cards[], int card_count)
{
    if (card_count < 0 || card_count > HAND_SIZE)
        return 0;

    /* Keep the last saved hand if the new write fails. */
    char temporary[] = PARTNER_FILE ".XXXXXX";
    int descriptor = mkstemp(temporary);
    if (descriptor < 0)
        return 0;
    FILE *file = fdopen(descriptor, "w");
    if (file == NULL) {
        close(descriptor);
        remove(temporary);
        return 0;
    }

    int saved = 1;
    for (int i = 0; i < card_count; ++i) {
        if (fprintf(file, "%d %d\n", (int)cards[i].suit, (int)cards[i].rank) < 0)
            saved = 0;
    }
    if (fclose(file) != 0)
        saved = 0;
    if (saved && rename(temporary, PARTNER_FILE) == 0)
        return 1;
    remove(temporary);
    return 0;
}

int read_partner_cards(Card cards[], int *card_count)
{
    *card_count = 0;
    FILE *file = fopen(PARTNER_FILE, "r");
    if (file == NULL)
        return 0;

    char line[8];
    int count = 0;
    while (fgets(line, sizeof(line), file) != NULL) {
        /* The writer stores two single-digit enum values per line. */
        if (count == HAND_SIZE || strlen(line) != 4 || line[1] != ' ' ||
            line[3] != '\n' || line[0] < '0' || line[0] >= '0' + SUIT_COUNT ||
            line[2] < '0' || line[2] >= '0' + RANK_COUNT) {
            fclose(file);
            return 0;
        }
        Card card = {(Suit)(line[0] - '0'), (Rank)(line[2] - '0')};
        for (int i = 0; i < count; ++i) {
            if (same_card(cards[i], card)) {
                fclose(file);
                return 0;
            }
        }
        cards[count++] = card;
    }

    int read_ok = !ferror(file);
    if (fclose(file) != 0 || !read_ok)
        return 0;
    *card_count = count;
    return 1;
}

int update_partner_card_file(const Player *partner)
{
    return save_partner_cards(partner->hand, partner->hand_count);
}

int remove_partner_card_from_file(Card card)
{
    Card cards[HAND_SIZE];
    int count;
    if (!read_partner_cards(cards, &count))
        return 0;
    for (int i = 0; i < count; ++i) {
        if (same_card(cards[i], card)) {
            for (int j = i; j < count - 1; ++j)
                cards[j] = cards[j + 1];
            return save_partner_cards(cards, count - 1);
        }
    }
    return 0;
}

int append_game_log(const char *message)
{
    FILE *file = fopen(LOG_FILE, "a");
    if (file != NULL) {
        int written = fprintf(file, "%s\n", message);
        if (fclose(file) == 0 && written >= 0)
            return 1;
    }
    fprintf(stderr, "Could not write to %s.\n", LOG_FILE);
    return 0;
}
