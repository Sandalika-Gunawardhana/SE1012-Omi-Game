/*
 * Terminal interface and user-facing game information.
 */
#include "ui.h"
#include "card.h"
#include <stdio.h>
#include <time.h>
#include <string.h>

void clear_screen(void)
{
    /* Portable enough for standard terminals; it does not affect gameplay. */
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
    printf("3. A trump selector gives all four initial cards, then picks trump.\n");
    printf("4. All hands receive eight cards. Each deal has eight tricks.\n");
    printf("5. Follow the leading suit if you have that suit.\n");
    printf("6. Highest trump wins; otherwise highest leading-suit card wins.\n");
    printf("7. The trick winner leads the next trick.\n");
    printf("8. Normal: trump team wins 1 point; loses 2 points to opponent.\n");
    printf("9. A 4-4 draw awards no points and activates special scoring.\n");
    printf("10. Special scoring: winning team receives 2 points; consecutive\n");
    printf("    draws keep the special condition until a team wins.\n");
    printf("11. First match to 10 or more points wins.\n");
    printf("12. Assumption: after deal 1, the rotating trump selector leads.\n");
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

void display_match_result(const GameState *game)
{
    printf("\n");
    print_separator();
    printf("MATCH COMPLETE\n");
    printf("Winner: Team %d\n", game->match_winner);
    printf("Final score: Team 1 %d - Team 2 %d\n",
           game->team_scores[0], game->team_scores[1]);
    print_separator();
}

int read_menu_choice(void)
{
    char input[32];
    while (1) {
        printf("Enter choice: ");
        if (fgets(input, sizeof(input), stdin) == NULL)
            return 4;
        char extra;
        int choice;
        if (sscanf(input, " %d %c", &choice, &extra) == 1 &&
            choice >= 1 && choice <= 4)
            return choice;
        printf("Invalid choice. Enter 1, 2, 3 or 4.\n");
    }
}

void print_timestamped_match_start(void)
{
    time_t now = time(NULL);
    struct tm *time_info = localtime(&now);
    char text[128];
    if (time_info == NULL)
        return;
    strftime(text, sizeof(text), "%Y-%m-%d %H:%M:%S", time_info);
    printf("Match started: %s\n", text);
}
