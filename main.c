#include "ui.h"
#include "game.h"
#include "file_handler.h"
#include <stdio.h>
#include <time.h>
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

static void get_timestamp(char timestamp[], size_t size)
{
    time_t now = time(NULL);
    struct tm *local_time = localtime(&now);
    if (local_time == NULL ||
        strftime(timestamp, size, "%Y-%m-%d %H:%M:%S", local_time) == 0)
        snprintf(timestamp, size, "Unknown time");
}

static void start_match(void)
{
    clear_screen();
    printf("NEW MATCH\n");
    print_separator();

    char timestamp[64];
    char log[256];
    get_timestamp(timestamp, sizeof(timestamp));
    snprintf(log, sizeof(log), "===== MATCH START %s =====", timestamp);
    append_game_log(log);
    printf("Match started: %s\n", timestamp);

    GameState game;
    init_game(&game);
    int result;
    do {
        result = deal_manager(&game);
        if (result < 0) {
            const char *reason = result == DEAL_INPUT_ENDED ?
                "Input ended" : "The deal could not continue. Check " PARTNER_FILE;
            printf("%s. Returning to the main menu.\n", reason);
            snprintf(log, sizeof(log), "MATCH ABORTED: %s", reason);
            append_game_log(log);
            return;
        }
    } while (result == 0);
    display_match_result(&game, result);

    get_timestamp(timestamp, sizeof(timestamp));
    snprintf(log, sizeof(log),
             "MATCH WINNER: Team %d | Final scores: Team 1 %d - Team 2 %d | Completed %s",
             result, game.team_scores[0],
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
