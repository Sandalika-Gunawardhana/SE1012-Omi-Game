#include "game.h"
#include "strategy.h"
#include "file_handler.h"
#include "ui.h"
#include "card.h"
#include <stdio.h>

void init_game(GameState *game)
{
    *game = (GameState){0};
    initialize_players(game->players);
    game->leading_suit = SUIT_COUNT;
}

void reset_deal(GameState *game)
{
    reset_player_hands(game->players);
    initialize_deck(game->deck, DECK_SIZE);
    shuffle_deck(game->deck, DECK_SIZE);
    game->team_tricks[0] = 0;
    game->team_tricks[1] = 0;
    game->current_trick.card_count = 0;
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
    int deck_index = INITIAL_HAND_SIZE * PLAYER_COUNT;
    for (int round = 0; round < INITIAL_HAND_SIZE; ++round) {
        for (int player = 0; player < PLAYER_COUNT; ++player) {
            distribute_card(&game->players[player], game->deck[deck_index++]);
        }
    }
}

int winning_card_index(const GameState *game)
{
    if (game->current_trick.card_count == 0)
        return -1;
    int winner = 0;
    for (int i = 1; i < game->current_trick.card_count; ++i) {
        if (card_beats(game->current_trick.cards[i],
                       game->current_trick.cards[winner], game->trump_suit))
            winner = i;
    }
    return winner;
}

int determine_trick_winner(const GameState *game)
{
    int winner = winning_card_index(game);
    return winner < 0 ? -1 : game->current_trick.player_indexes[winner];
}

int get_next_player(int player_index)
{
    return (player_index + 1) % PLAYER_COUNT;
}

int get_team_for_player(int player_index)
{
    return (player_index % 2 == 0) ? 0 : 1;
}

int is_card_legal(const Player *player, int hand_index, Suit leading_suit)
{
    if (hand_index < 0 || hand_index >= player->hand_count)
        return 0;
    if (leading_suit == SUIT_COUNT || !hand_has_suit(player, leading_suit))
        return 1;
    return player->hand[hand_index].suit == leading_suit;
}

int manage_trick(GameState *game, int leader)
{
    game->current_trick.card_count = 0;
    game->leading_suit = SUIT_COUNT;
    int player_index = leader;

    for (int turn = 0; turn < PLAYER_COUNT; ++turn) {
        Player *player = &game->players[player_index];
        int hand_index;
        if (player->is_human) {
            hand_index = select_human_card(player, game->leading_suit);
            if (hand_index < 0)
                return DEAL_INPUT_ENDED;
        } else if (player_index == PARTNER_INDEX) {
            hand_index = partner_strategy(player, game);
        } else {
            hand_index = opponent_strategy(player, game);
        }

        if (!is_card_legal(player, hand_index, game->leading_suit))
            return DEAL_ERROR;

        Card played = player->hand[hand_index];
        if (player_index == PARTNER_INDEX &&
            !remove_partner_card_from_file(played))
            return DEAL_ERROR;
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

        player_index = get_next_player(player_index);
    }

    display_trick(game);
    int winner = determine_trick_winner(game);
    game->team_tricks[get_team_for_player(winner)]++;
    printf("Trick winner: %s (Team %d)\n",
           game->players[winner].name,
           get_team_for_player(winner) + 1);
    printf("Tricks so far: Team 1 %d - Team 2 %d\n",
           game->team_tricks[0], game->team_tricks[1]);
    char log[160];
    snprintf(log, sizeof(log),
             "Trick winner: Player %d; Team tricks: %d-%d",
             winner + 1, game->team_tricks[0], game->team_tricks[1]);
    append_game_log(log);
    return winner;
}

void update_match_scores(GameState *game, int trump_team)
{
    int team1 = game->team_tricks[0];
    int team2 = game->team_tricks[1];
    char log[160];
    if (team1 == team2) {
        game->special_scoring = 1;
        printf("Draw. Special scoring applies to the next deal.\n");
        snprintf(log, sizeof(log),
                 "Draw 4-4: special scoring activated. Scores: %d-%d",
                 game->team_scores[0], game->team_scores[1]);
        append_game_log(log);
        display_deal_result(game, trump_team, 0, 0);
        return;
    }

    int winning_team = team1 > team2 ? 0 : 1;
    int points = (game->special_scoring || winning_team != trump_team) ? 2 : 1;
    game->special_scoring = 0;
    game->team_scores[winning_team] += points;
    display_deal_result(game, trump_team, winning_team == 0 ? points : 0,
                        winning_team == 1 ? points : 0);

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

    char header[160];
    snprintf(header, sizeof(header),
             "=== Deal %d === | Special scoring: %s",
             game->deal_number, game->special_scoring ? "YES" : "NO");
    append_game_log(header);
    printf("\n%s\n", header);

    distribute_initial_four(game);
    if (!update_partner_card_file(&game->players[PARTNER_INDEX]))
        return DEAL_ERROR;
    append_game_log("Initial deal: 4 cards per player");
    printf("Initial cards have been distributed.\n");

    int selector = game->trump_selector;
    char log[160];
    snprintf(log, sizeof(log), "Trump selector: Player %d", selector + 1);
    append_game_log(log);
    if (game->players[selector].is_human) {
        printf("\nYour initial four cards:\n");
        display_human_hand(&game->players[selector], SUIT_COUNT);
        if (!human_select_trump(&game->trump_suit))
            return DEAL_INPUT_ENDED;
        printf("You selected trump: %s\n",
               card_suit_name(game->trump_suit));
    } else {
        game->trump_suit = computer_select_trump(&game->players[selector]);
        printf("%s selected trump: %s\n",
               game->players[selector].name,
               card_suit_name(game->trump_suit));
    }

    snprintf(log, sizeof(log),
             "Trump: %s selected by Player %d",
             card_suit_name(game->trump_suit), selector + 1);
    append_game_log(log);

    distribute_remaining_four(game);
    if (!update_partner_card_file(&game->players[PARTNER_INDEX]))
        return DEAL_ERROR;
    append_game_log("Remaining deal: 8 cards per player");
    int leader = selector;
    printf("First trick leader: %s\n", game->players[leader].name);

    for (int trick = 1; trick <= HAND_SIZE; ++trick) {
        printf("\n--- Trick %d of %d ---\n", trick, HAND_SIZE);
        printf("Trump: %s | Leader: %s\n",
               card_suit_name(game->trump_suit),
               game->players[leader].name);
        snprintf(log, sizeof(log),
                 "Trick %d leader: Player %d",
                 trick, leader + 1);
        append_game_log(log);
        int winner = manage_trick(game, leader);
        if (winner < 0)
            return winner;
        leader = winner;
    }

    int trump_team = get_team_for_player(selector);
    printf("\nDeal tricks: Team 1 %d - Team 2 %d\n",
           game->team_tricks[0], game->team_tricks[1]);
    update_match_scores(game, trump_team);
    game->trump_selector = get_next_player(selector);
    return check_match_winner(game);
}
