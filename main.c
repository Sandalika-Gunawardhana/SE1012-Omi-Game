/*
 * Program entry point and main menu for the Omi card game.
 */
#include "ui.h"
#include "game.h"
#include "file_handler.h"
#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>

static void show_previous_log(void)
{
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        printf("No previous game log exists.\n");
        return;
    }
    clear_screen();
    printf("PREVIOUS GAME LOG\n");
    print_separator();
    char line[256];
    while (fgets(line, sizeof(line), file) != NULL)
        printf("%s", line);
    fclose(file);
    print_separator();
}

static void start_match(void)
{
    clear_screen();
    printf("NEW MATCH\n");
    print_separator();

    time_t now = time(NULL);
    struct tm *time_info = localtime(&now);
    char timestamp[64];
    if (time_info != NULL) {
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S",
                 time_info);
    } else {
        snprintf(timestamp, sizeof(timestamp), "Unknown time");
    }
    char log[256];
    snprintf(log, sizeof(log),
             "===== MATCH START %s =====", timestamp);
    append_game_log(log);
    print_timestamped_match_start();

    GameState game;
    init_game(&game);
    while (check_match_winner(&game) == 0) {
        int result = deal_manager(&game);
        if (result < 0) {
            printf("End of input received. Returning to main menu.\n");
            return;
        }
    }
    game.match_over = 1;
    game.match_winner = check_match_winner(&game);
    display_match_result(&game);

    now = time(NULL);
    time_info = localtime(&now);
    if (time_info != NULL)
        strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S",
                 time_info);
    snprintf(log, sizeof(log),
             "MATCH WINNER: Team %d | Final scores: Team 1 %d - Team 2 %d | Completed %s",
             game.match_winner, game.team_scores[0],
             game.team_scores[1], timestamp);
    append_game_log(log);

    printf("Press Enter to return to the menu...");
    char input[16];
    fgets(input, sizeof(input), stdin);
}

int main(void)
{
    srand((unsigned int)time(NULL));
    while (1) {
        display_main_menu();
        int choice = read_menu_choice();
        if (choice == 1)
            start_match();
        else if (choice == 2)
            display_game_rules();
        else if (choice == 3)
            show_previous_log();
        else
            break;
        if (choice != 1) {
            printf("Press Enter to continue...");
            char input[16];
            fgets(input, sizeof(input), stdin);
        }
    }
    printf("Goodbye.\n");
    return 0;
}
