/*
 * Core deal, trick, scoring and match-state implementation.
 */
#include "game.h"
#include "strategy.h"
#include "file_handler.h"
#include "ui.h"
#include "card.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void init_game(GameState *game)
{
    memset(game, 0, sizeof(*game));
    initialize_players(game->players);
    game->trump_suit = SUIT_CLUBS;
    game->leading_suit = SUIT_CLUBS;
    game->trump_selector = 0;
    game->deal_number = 0;
}

void reset_deal(GameState *game)
{
    reset_player_hands(game->players);
    initialize_deck(game->deck, 32);
    shuffle_deck(game->deck, 32);
    game->team_tricks[0] = 0;
    game->team_tricks[1] = 0;
    game->current_trick.card_count = 0;
    memset(game->current_trick.cards, 0, sizeof(game->current_trick.cards));
    reset_partner_card_file();
}

void distribute_initial_four(GameState *game)
{
    int deck_index = 0;
    for (int round = 0; round < INITIAL_HAND_SIZE; ++round) {
        for (int player = 0; player < PLAYER_COUNT; ++player) {
            distribute_card(&game->players[player], game->deck[deck_index++]);
        }
    }
}

void distribute_remaining_four(GameState *game)
{
    int deck_index = 16;
    for (int round = 0; round < INITIAL_HAND_SIZE; ++round) {
        for (int player = 0; player < PLAYER_COUNT; ++player) {
            distribute_card(&game->players[player], game->deck[deck_index++]);
        }
    }
    update_partner_card_file(&game->players[2]);
}

int distribute_card_from_deck(GameState *game)
{
    (void)game;
    return 1;
}

void start_trick(GameState *game, int leader)
{
    game->trick_leader = leader;
    game->current_trick.card_count = 0;
    game->leading_suit = SUIT_CLUBS;
}

int determine_trick_winner(const GameState *game)
{
    if (game->current_trick.card_count == 0)
        return -1;
    int winner_index = 0;
    for (int i = 1; i < game->current_trick.card_count; ++i) {
        Card candidate = game->current_trick.cards[i];
        Card winner = game->current_trick.cards[winner_index];
        if (candidate.suit == game->trump_suit &&
            winner.suit != game->trump_suit) {
            winner_index = i;
        } else if (candidate.suit == winner.suit &&
                   candidate.rank > winner.rank) {
            winner_index = i;
        }
    }
    return game->current_trick.player_indexes[winner_index];
}

int get_next_player(int player_index)
{
    return (player_index + 1) % PLAYER_COUNT;
}

int get_team_for_player(int player_index)
{
    return (player_index % 2 == 0) ? 0 : 1;
}

int is_card_legal(Player *player, int hand_index, Suit leading_suit)
{
    if (hand_index < 0 || hand_index >= player->hand_count)
        return 0;
    if (!hand_has_suit(player, leading_suit))
        return 1;
    return player->hand[hand_index].suit == leading_suit;
}

void display_human_hand(const Player *player)
{
    printf("\n%s's hand:\n", player->name);
    printf("  No.  Card\n");
    printf("  ---- ---------------\n");
    for (int i = 0; i < player->hand_count; ++i) {
        printf("  %2d   %s of %s\n", i + 1,
               card_rank_name(player->hand[i].rank),
               card_suit_name(player->hand[i].suit));
    }
}

int human_select_trump(Suit *trump)
{
    char input[32];
    while (1) {
        printf("Select trump suit (1=Clubs, 2=Diamonds, 3=Hearts, 4=Spades): ");
        if (fgets(input, sizeof(input), stdin) == NULL)
            return 0;
        char extra;
        int choice;
        if (sscanf(input, " %d %c", &choice, &extra) == 1 &&
            choice >= 1 && choice <= 4) {
            *trump = (Suit)(choice - 1);
            return 1;
        }
        printf("Invalid choice. Enter a number from 1 to 4.\n");
    }
}

int select_human_card(Player *player, Suit leading_suit, Suit trump_suit)
{
    (void)trump_suit;
    char input[32];
    while (1) {
        display_human_hand(player);
        printf("Legal choices are marked by following the leading suit");
        if (hand_has_suit(player, leading_suit))
            printf(" (%s).", card_suit_name(leading_suit));
        else
            printf(" (you may play any suit).");
        printf("\nEnter card number: ");
        if (fgets(input, sizeof(input), stdin) == NULL)
            return -1;
        char extra;
        int choice;
        if (sscanf(input, " %d %c", &choice, &extra) == 1 &&
            choice >= 1 && choice <= player->hand_count) {
            int index = choice - 1;
            if (is_card_legal(player, index, leading_suit))
                return index;
            printf("Illegal card: you must follow %s.\n",
                   card_suit_name(leading_suit));
        } else {
            printf("Invalid input. Enter a number in the displayed range.\n");
        }
    }
}

int manage_trick(GameState *game, int leader)
{
    start_trick(game, leader);
    int player_index = leader;

    for (int turn = 0; turn < PLAYER_COUNT; ++turn) {
        Player *player = &game->players[player_index];
        int hand_index;
        if (game->current_trick.card_count == 0) {
            if (player->is_human) {
                hand_index = select_human_card(player, SUIT_CLUBS,
                                               game->trump_suit);
                if (hand_index < 0)
                    return -1;
                game->leading_suit = player->hand[hand_index].suit;
            } else if (player_index == 2) {
                hand_index = partner_strategy(player, game);
            } else {
                hand_index = opponent_strategy(player, game);
            }
        } else {
            if (player->is_human) {
                hand_index = select_human_card(player, game->leading_suit,
                                               game->trump_suit);
                if (hand_index < 0)
                    return -1;
            } else if (player_index == 2) {
                hand_index = partner_strategy(player, game);
            } else {
                hand_index = opponent_strategy(player, game);
            }
        }

        if (hand_index < 0 || !is_card_legal(player, hand_index,
                                             game->current_trick.card_count == 0
                                             ? player->hand[hand_index].suit
                                             : game->leading_suit))
            hand_index = find_legal_move(player, game->leading_suit,
                                         game->trump_suit);
        if (hand_index < 0)
            hand_index = 0;

        Card played = player->hand[hand_index];
        if (game->current_trick.card_count == 0)
            game->leading_suit = played.suit;
        int trick_index = game->current_trick.card_count;
        game->current_trick.cards[trick_index] = played;
        game->current_trick.player_indexes[trick_index] = player_index;
        ++game->current_trick.card_count;

        printf("%s plays %s of %s.\n", player->name,
               card_rank_name(played.rank), card_suit_name(played.suit));
        char log[160];
        snprintf(log, sizeof(log), "Trick card: Player %d %s of %s",
                 player_index + 1, card_rank_name(played.rank),
                 card_suit_name(played.suit));
        append_game_log(log);

        remove_card_at(player, hand_index);
        if (player_index == 2)
            remove_partner_card_from_file(played);

        player_index = get_next_player(player_index);
    }

    display_trick(game);
    int winner = determine_trick_winner(game);
    game->players[winner].tricks_won++;
    game->team_tricks[get_team_for_player(winner)]++;
    printf("Trick winner: %s (Team %d)\n",
           game->players[winner].name,
           get_team_for_player(winner) + 1);
    char log[160];
    snprintf(log, sizeof(log),
             "Trick winner: Player %d; Team tricks: %d-%d",
             winner + 1, game->team_tricks[0], game->team_tricks[1]);
    append_game_log(log);
    return winner;
}

int calculate_deal_points(const GameState *game, int team_tricks[2],
                          int trump_team)
{
    (void)game;
    if (team_tricks[0] == 4 && team_tricks[1] == 4)
        return 0;
    int winning_team = team_tricks[0] > team_tricks[1] ? 0 : 1;
    if (game->special_scoring)
        return winning_team == trump_team ? 2 : 2;
    return winning_team == trump_team ? 1 : 2;
}

void update_match_scores(GameState *game, int trump_team)
{
    int team1 = game->team_tricks[0];
    int team2 = game->team_tricks[1];
    if (team1 == team2) {
        game->special_scoring = 1;
        append_game_log("Draw 4-4: special scoring activated for next deal.");
        return;
    }

    int winning_team = team1 > team2 ? 0 : 1;
    int points;
    if (game->special_scoring) {
        points = 2;
        game->special_scoring = 0;
    } else {
        points = (winning_team == trump_team) ? 1 : 2;
    }
    game->team_scores[winning_team] += points;

    char log[160];
    snprintf(log, sizeof(log),
             "Deal result: Team %d wins. Points awarded: %d. Scores: %d-%d",
             winning_team + 1, points,
             game->team_scores[0], game->team_scores[1]);
    append_game_log(log);
}

int check_match_winner(const GameState *game)
{
    if (game->team_scores[0] >= MATCH_TARGET)
        return 1;
    if (game->team_scores[1] >= MATCH_TARGET)
        return 2;
    return 0;
}

int deal_manager(GameState *game)
{
    ++game->deal_number;
    reset_deal(game);
    srand((unsigned int)time(NULL) ^ (unsigned int)game->deal_number);

    char header[160];
    snprintf(header, sizeof(header),
             "=== Deal %d === | Special scoring: %s",
             game->deal_number, game->special_scoring ? "YES" : "NO");
    append_game_log(header);
    printf("\n%s\n", header);

    distribute_initial_four(game);
    save_partner_cards(game->players[2].hand, game->players[2].hand_count);
    printf("Initial cards have been distributed.\n");

    int selector = game->trump_selector;
    char selector_log[160];
    snprintf(selector_log, sizeof(selector_log),
             "Trump selector: Player %d", selector + 1);
    append_game_log(selector_log);
    if (selector == 0) {
        printf("\nYour initial four cards:\n");
        display_human_hand(&game->players[0]);
        if (!human_select_trump(&game->trump_suit))
            return -1;
        printf("You selected trump: %s\n",
               card_suit_name(game->trump_suit));
    } else {
        game->trump_suit = computer_select_trump(&game->players[selector]);
        printf("%s selected trump: %s\n",
               game->players[selector].name,
               card_suit_name(game->trump_suit));
    }

    char log[160];
    snprintf(log, sizeof(log),
             "Trump: %s selected by Player %d",
             card_suit_name(game->trump_suit), selector + 1);
    append_game_log(log);

    distribute_remaining_four(game);
    int leader = (game->deal_number == 1) ? 0 : selector;
    printf("First trick leader: %s\n", game->players[leader].name);

    for (int trick = 1; trick <= 8; ++trick) {
        printf("\n--- Trick %d of 8 ---\n", trick);
        printf("Trump: %s | Leader: %s\n",
               card_suit_name(game->trump_suit),
               game->players[leader].name);
        snprintf(log, sizeof(log),
                 "Trick %d leader: Player %d",
                 trick, leader + 1);
        append_game_log(log);
        int winner = manage_trick(game, leader);
        if (winner < 0)
            return -1;
        leader = winner;
    }

    int trump_team = get_team_for_player(selector);
    printf("\nDeal tricks: Team 1 %d - Team 2 %d\n",
           game->team_tricks[0], game->team_tricks[1]);
    update_match_scores(game, trump_team);
    game->trump_selector = (game->trump_selector + 1) % PLAYER_COUNT;
    return check_match_winner(game);
}
