#include "ui.h"
#include "card.h"
#include <stdio.h>
#include <ctype.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

void clear_screen(void)
{
    printf("\033[2J\033[H");
}

void print_separator(void)
{
    printf("------------------------------------------------------------\n");
}

void display_main_menu(void)
{
    clear_screen();
    print_separator();
    printf("             SE1012 OMI GAME\n");
    print_separator();
    printf("1. Start New Game\n");
    printf("2. View Game Rules\n");
    printf("3. View Previous Game Log\n");
    printf("4. Exit\n");
    print_separator();
}

void display_game_rules(void)
{
    clear_screen();
    printf("OMI GAME RULES\n");
    print_separator();
    printf("1. The 32-card deck contains 7,8,9,10,J,Q,K,A in four suits.\n");
    printf("2. Four players form two teams: 1+3 and 2+4.\n");
    printf("3. Each player gets four cards before the selector picks trump.\n");
    printf("4. All hands receive eight cards. Each deal has eight tricks.\n");
    printf("5. Follow the leading suit if you have that suit.\n");
    printf("6. Highest trump wins; otherwise highest leading-suit card wins.\n");
    printf("7. The trick winner leads the next trick.\n");
    printf("8. Normal: trump team wins 1 point; loses 2 points to opponent.\n");
    printf("9. A 4-4 draw awards no points and activates special scoring.\n");
    printf("10. Special scoring: winning team receives 2 points; consecutive\n");
    printf("    draws keep the special condition until a team wins.\n");
    printf("11. The first team to reach 10 or more points wins.\n");
    printf("12. The trump selector leads each deal and rotates clockwise.\n");
    print_separator();
}

void display_trick(const GameState *game)
{
    printf("\nCurrent trick played:\n");
    for (int i = 0; i < game->current_trick.card_count; ++i) {
        int player = game->current_trick.player_indexes[i];
        Card card = game->current_trick.cards[i];
        printf("  Player %d - %s of %s\n", player + 1,
               card_rank_name(card.rank), card_suit_name(card.suit));
    }
    printf("Leading suit: %s | Trump: %s\n",
           card_suit_name(game->leading_suit),
           card_suit_name(game->trump_suit));
}

void display_deal_result(const GameState *game, int trump_team,
                         int points_team1, int points_team2)
{
    printf("Trump team: Team %d\n", trump_team + 1);
    printf("Deal points: Team 1 +%d, Team 2 +%d\n",
           points_team1, points_team2);
    printf("Cumulative score: Team 1 %d - Team 2 %d\n",
           game->team_scores[0], game->team_scores[1]);
}

void display_match_result(const GameState *game, int winner)
{
    printf("\n");
    print_separator();
    printf("MATCH COMPLETE\n");
    printf("Winner: Team %d\n", winner);
    printf("Final score: Team 1 %d - Team 2 %d\n",
           game->team_scores[0], game->team_scores[1]);
    print_separator();
}

/* Read one whole line so a long entry cannot answer two prompts. */
int read_number(FILE *input, int minimum, int maximum, int *number)
{
    char line[64];
    if (fgets(line, sizeof(line), input) == NULL)
        return -1;
    if (strchr(line, '\n') == NULL && !feof(input)) {
        int next;
        do {
            next = fgetc(input);
        } while (next != '\n' && next != EOF);
        return 0;
    }

    char *end;
    errno = 0;
    long value = strtol(line, &end, 10);
    if (end == line || errno == ERANGE || value < minimum || value > maximum)
        return 0;
    while (isspace((unsigned char)*end))
        ++end;
    if (*end != '\0')
        return 0;

    *number = (int)value;
    return 1;
}

int read_menu_choice(void)
{
    while (1) {
        int choice;
        printf("Enter choice: ");
        int result = read_number(stdin, 1, 4, &choice);
        if (result < 0)
            return 4;
        if (result > 0)
            return choice;
        printf("Invalid choice. Enter a number from 1 to 4.\n");
    }
}

void display_human_hand(const Player *player, Suit leading_suit)
{
    printf("\n%s's hand (playable cards marked *):\n", player->name);
    for (int i = 0; i < player->hand_count; ++i) {
        printf("  %2d %c %s of %s\n", i + 1,
               is_card_legal(player, i, leading_suit) ? '*' : ' ',
               card_rank_name(player->hand[i].rank),
               card_suit_name(player->hand[i].suit));
    }
}

int human_select_trump(Suit *trump)
{
    while (1) {
        int choice;
        printf("Select trump (1=Clubs, 2=Diamonds, 3=Hearts, 4=Spades): ");
        int result = read_number(stdin, 1, SUIT_COUNT, &choice);
        if (result < 0)
            return 0;
        if (result > 0) {
            *trump = (Suit)(choice - 1);
            return 1;
        }
        printf("Invalid choice. Enter a number from 1 to 4.\n");
    }
}

int select_human_card(const Player *player, Suit leading_suit)
{
    display_human_hand(player, leading_suit);
    while (1) {
        int choice;
        printf("Enter card number: ");
        int result = read_number(stdin, 1, player->hand_count, &choice);
        if (result < 0)
            return -1;
        if (result == 0) {
            printf("Invalid input. Enter a number from 1 to %d.\n",
                   player->hand_count);
        } else if (!is_card_legal(player, choice - 1, leading_suit)) {
            printf("Illegal card. You must follow %s.\n",
                   card_suit_name(leading_suit));
        } else {
            return choice - 1;
        }
    }
}
