#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "player.h"

#define PARTNER_FILE "partner_cards.txt"
#define LOG_FILE "game_log.txt"

int save_partner_cards(const Card cards[], int card_count);
int read_partner_cards(Card cards[], int *card_count);
int update_partner_card_file(Player *partner);
int remove_partner_card_from_file(Card card);
int append_game_log(const char *message);
int reset_partner_card_file(void);

#endif
