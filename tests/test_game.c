#include "card.h"
#include "player.h"
#include "game.h"
#include "strategy.h"
#include "file_handler.h"
#include "ui.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void test_deck(void)
{
    Card deck[32];
    initialize_deck(deck, 32);
    assert(sizeof(deck) / sizeof(deck[0]) == 32);
    int unique = 0;
    for (int i = 0; i < 32; ++i) {
        int found = 0;
        for (int j = 0; j < 32; ++j)
            if (i != j && same_card(deck[i], deck[j]))
                found++;
        assert(found == 0);
        ++unique;
    }
    assert(unique == 32);
}

static void test_suit_counts(void)
{
    Card deck[32];
    initialize_deck(deck, 32);
    for (Suit suit = SUIT_CLUBS; suit < SUIT_COUNT; ++suit) {
        int count = 0;
        for (int i = 0; i < 32; ++i)
            if (deck[i].suit == suit)
                ++count;
        assert(count == 8);
    }
}

static void test_shuffle(void)
{
    Card deck[32];
    initialize_deck(deck, 32);
    srand(1234);
    shuffle_deck(deck, 32);
    for (int suit = SUIT_CLUBS; suit < SUIT_COUNT; ++suit)
        for (int rank = RANK_7; rank < RANK_COUNT; ++rank) {
            Card wanted;
            card_init(&wanted, (Suit)suit, (Rank)rank);
            int count = 0;
            for (int i = 0; i < 32; ++i)
                if (same_card(deck[i], wanted))
                    ++count;
            assert(count == 1);
        }
}

static void test_distribution(void)
{
    GameState game;
    init_game(&game);
    reset_deal(&game);
    distribute_initial_four(&game);
    for (int i = 0; i < PLAYER_COUNT; ++i)
        assert(game.players[i].hand_count == 4);
    distribute_remaining_four(&game);
    for (int i = 0; i < PLAYER_COUNT; ++i)
        assert(game.players[i].hand_count == 8);
    for (int i = 0; i < PLAYER_COUNT; ++i)
        for (int j = i + 1; j < PLAYER_COUNT; ++j)
            for (int a = 0; a < game.players[i].hand_count; ++a)
                for (int b = 0; b < game.players[j].hand_count; ++b)
                    assert(!same_card(game.players[i].hand[a],
                                      game.players[j].hand[b]));
}

static void test_valid_moves(void)
{
    Player player = {0};
    player.hand_count = 3;
    card_init(&player.hand[0], SUIT_CLUBS, RANK_7);
    card_init(&player.hand[1], SUIT_HEARTS, RANK_K);
    card_init(&player.hand[2], SUIT_CLUBS, RANK_A);
    assert(!is_card_legal(&player, -1, SUIT_CLUBS));
    assert(!is_card_legal(&player, player.hand_count, SUIT_CLUBS));
    assert(is_card_legal(&player, 1, SUIT_COUNT));
    assert(!is_card_legal(&player, 1, SUIT_CLUBS));
    assert(is_card_legal(&player, 0, SUIT_CLUBS));
    assert(is_card_legal(&player, 2, SUIT_CLUBS));
    Player no_lead = player;
    no_lead.hand_count = 1;
    card_init(&no_lead.hand[0], SUIT_DIAMONDS, RANK_10);
    assert(is_card_legal(&no_lead, 0, SUIT_CLUBS));
}

static int count_leading_suit(GameState *game)
{
    int count = 0;
    for (int i = 0; i < game->current_trick.card_count; ++i)
        if (game->current_trick.cards[i].suit == game->leading_suit)
            ++count;
    return count;
}

static void test_winners(void)
{
    GameState game;
    init_game(&game);
    game.trump_suit = SUIT_SPADES;
    game.leading_suit = SUIT_HEARTS;
    game.current_trick.card_count = 3;
    card_init(&game.current_trick.cards[0], SUIT_HEARTS, RANK_9);
    card_init(&game.current_trick.cards[1], SUIT_HEARTS, RANK_K);
    card_init(&game.current_trick.cards[2], SUIT_DIAMONDS, RANK_A);
    game.current_trick.player_indexes[0] = 0;
    game.current_trick.player_indexes[1] = 1;
    game.current_trick.player_indexes[2] = 2;
    assert(determine_trick_winner(&game) == 1);
    assert(count_leading_suit(&game) == 2);

    card_init(&game.current_trick.cards[2], SUIT_SPADES, RANK_7);
    assert(determine_trick_winner(&game) == 2);

    card_init(&game.current_trick.cards[0], SUIT_HEARTS, RANK_10);
    card_init(&game.current_trick.cards[1], SUIT_HEARTS, RANK_A);
    card_init(&game.current_trick.cards[2], SUIT_SPADES, RANK_J);
    card_init(&game.current_trick.cards[1], SUIT_SPADES, RANK_7);
    assert(determine_trick_winner(&game) == 2);

    game.current_trick.card_count = 2;
    card_init(&game.current_trick.cards[0], SUIT_HEARTS, RANK_A);
    card_init(&game.current_trick.cards[1], SUIT_CLUBS, RANK_A);
    game.current_trick.player_indexes[0] = 0;
    game.current_trick.player_indexes[1] = 1;
    assert(determine_trick_winner(&game) == 0);
}

static void test_scoring(void)
{
    GameState game;
    init_game(&game);
    game.team_tricks[0] = 5;
    game.team_tricks[1] = 3;
    game.special_scoring = 0;
    update_match_scores(&game, 0);
    assert(game.team_scores[0] == 1);

    init_game(&game);
    game.team_tricks[0] = 3;
    game.team_tricks[1] = 5;
    update_match_scores(&game, 0);
    assert(game.team_scores[1] == 2);

    init_game(&game);
    game.team_tricks[0] = 4;
    game.team_tricks[1] = 4;
    update_match_scores(&game, 0);
    assert(game.special_scoring == 1);
    assert(game.team_scores[0] == 0 && game.team_scores[1] == 0);

    game.team_tricks[0] = 4;
    game.team_tricks[1] = 4;
    update_match_scores(&game, 1);
    assert(game.special_scoring == 1);

    assert(game.team_scores[0] == 0 && game.team_scores[1] == 0);
    game.team_tricks[0] = 5;
    game.team_tricks[1] = 3;
    update_match_scores(&game, 1);
    assert(game.team_scores[0] == 2);
    assert(game.special_scoring == 0);
}

static void test_partner_and_file(void)
{
    Card cards[HAND_SIZE];
    card_init(&cards[0], SUIT_CLUBS, RANK_7);
    card_init(&cards[1], SUIT_HEARTS, RANK_K);
    assert(save_partner_cards(cards, 2));
    int count = 0;
    Card read[HAND_SIZE];
    assert(read_partner_cards(read, &count));
    assert(count == 2 && same_card(read[0], cards[0]));
    assert(remove_partner_card_from_file(cards[0]));
    assert(read_partner_cards(read, &count));
    assert(count == 1 && same_card(read[0], cards[1]));

    Player partner = {0};
    partner.hand_count = 2;
    partner.hand[0] = cards[0];
    partner.hand[1] = cards[1];
    assert(update_partner_card_file(&partner));
    remove_card_at(&partner, find_card_index(&partner, cards[0]));
    assert(partner.hand_count == 1);
}

static void test_partner_strategy(void)
{
    GameState game;
    init_game(&game);
    game.trump_suit = SUIT_SPADES;
    game.leading_suit = SUIT_CLUBS;
    game.current_trick.card_count = 1;
    card_init(&game.current_trick.cards[0], SUIT_CLUBS, RANK_10);
    game.current_trick.player_indexes[0] = 0;
    Player partner = game.players[2];
    partner.hand_count = 3;
    card_init(&partner.hand[0], SUIT_CLUBS, RANK_7);
    card_init(&partner.hand[1], SUIT_CLUBS, RANK_Q);
    card_init(&partner.hand[2], SUIT_SPADES, RANK_A);
    assert(update_partner_card_file(&partner));
    int move = partner_strategy(&partner, &game);
    assert(move == 0);

    game.current_trick.player_indexes[0] = 1;
    assert(partner_strategy(&partner, &game) == 1);
    game.current_trick.card_count = 0;
    Card reordered[] = {partner.hand[2], partner.hand[0], partner.hand[1]};
    assert(save_partner_cards(reordered, 3));
    assert(partner_strategy(&partner, &game) == 2);

    reordered[0] = (Card){SUIT_DIAMONDS, RANK_A};
    assert(save_partner_cards(reordered, 3));
    assert(partner_strategy(&partner, &game) == -1);
}

static void test_opponent_strategy(void)
{
    GameState game;
    init_game(&game);
    Player *opponent = &game.players[1];
    distribute_card(opponent, (Card){SUIT_CLUBS, RANK_7});
    distribute_card(opponent, (Card){SUIT_HEARTS, RANK_A});
    distribute_card(opponent, (Card){SUIT_CLUBS, RANK_J});
    assert(opponent_strategy(opponent, &game) == 1);
    game.trump_suit = SUIT_HEARTS;
    game.leading_suit = SUIT_CLUBS;
    game.current_trick.card_count = 1;
    game.current_trick.player_indexes[0] = 0;
    game.current_trick.cards[0] = (Card){SUIT_CLUBS, RANK_10};
    assert(opponent_strategy(opponent, &game) == 2);
    game.current_trick.player_indexes[0] = 3;
    assert(opponent_strategy(opponent, &game) == 0);

    Player selector = {0};
    distribute_card(&selector, (Card){SUIT_CLUBS, RANK_A});
    distribute_card(&selector, (Card){SUIT_SPADES, RANK_K});
    distribute_card(&selector, (Card){SUIT_SPADES, RANK_Q});
    distribute_card(&selector, (Card){SUIT_HEARTS, RANK_7});
    assert(computer_select_trump(&selector) == SUIT_SPADES);
}

static void test_bad_partner_file(void)
{
    static const char *bad_hands[] = {
        "0 1\n0 1\n", "1 0\ninvalid\n", "9 1\n", "2 9\n",
        "0 999999999999999999999999\n", "0 1",
        "0 0\n0 1\n0 2\n0 3\n0 4\n0 5\n0 6\n0 7\n1 0\n"
    };
    Card cards[HAND_SIZE];
    int count;
    for (size_t i = 0; i < sizeof(bad_hands) / sizeof(bad_hands[0]); ++i) {
        FILE *file = fopen(PARTNER_FILE, "w");
        assert(file != NULL);
        assert(fputs(bad_hands[i], file) >= 0);
        assert(fclose(file) == 0);
        assert(!read_partner_cards(cards, &count));
        assert(count == 0);
        assert(!remove_partner_card_from_file((Card){SUIT_CLUBS, RANK_8}));
    }
}

static void test_number_input(void)
{
    FILE *input = tmpfile();
    assert(input != NULL);
    fputs("words\n2 extra\n0\n5\n99999999999999999999999999\n", input);
    fputs("2                                                                   4\n", input);
    fputs(" 3 \n4", input);
    rewind(input);
    int choice = -1;
    for (int i = 0; i < 6; ++i)
        assert(read_number(input, 1, 4, &choice) == 0);
    assert(read_number(input, 1, 4, &choice) == 1 && choice == 3);
    assert(read_number(input, 1, 4, &choice) == 1 && choice == 4);
    assert(read_number(input, 1, 4, &choice) == -1);
    fclose(input);
}

/* Replay logged plays to check deal rotation, legal moves and trick results. */
static void check_deal_log(int selector, const GameState *game)
{
    FILE *file = fopen(LOG_FILE, "r");
    assert(file != NULL);
    char line[160];
    int logged_selector, trick_number, player, logged_winner, team1, team2;
    int leader = selector;
    int trick = 0;
    int turn = 0;
    int totals[2] = {0};
    int deal_phase = 0;
    Card plays[HAND_SIZE][PLAYER_COUNT];
    int players[HAND_SIZE][PLAYER_COUNT];
    int seen[SUIT_COUNT][RANK_COUNT] = {{0}};
    while (fgets(line, sizeof(line), file) != NULL) {
        char rank_name[8], suit_name[16];
        if (strcmp(line, "Initial deal: 4 cards per player\n") == 0) {
            assert(deal_phase == 0);
            deal_phase = 1;
        } else if (sscanf(line, "Trump selector: Player %d", &logged_selector) == 1) {
            assert(deal_phase == 1 && logged_selector == selector + 1);
            deal_phase = 2;
        } else if (sscanf(line, "Trump: %15s selected by Player %d",
                          suit_name, &logged_selector) == 2) {
            assert(deal_phase == 2 && logged_selector == selector + 1);
            assert(strcmp(suit_name, card_suit_name(game->trump_suit)) == 0);
            deal_phase = 3;
        } else if (strcmp(line, "Remaining deal: 8 cards per player\n") == 0) {
            assert(deal_phase == 3);
            deal_phase = 4;
        } else if (sscanf(line, "Trick %d leader: Player %d",
                          &trick_number, &player) == 2) {
            assert(deal_phase == 4 && trick_number == trick + 1);
            assert(player == leader + 1);
        } else if (sscanf(line, "Trick card: Player %d %7s of %15s",
                          &player, rank_name, suit_name) == 3) {
            assert(trick < HAND_SIZE && turn < PLAYER_COUNT);
            assert(player - 1 == (leader + turn) % PLAYER_COUNT);
            Suit suit = SUIT_CLUBS;
            Rank rank = RANK_7;
            while (suit < SUIT_COUNT && strcmp(card_suit_name(suit), suit_name))
                ++suit;
            while (rank < RANK_COUNT && strcmp(card_rank_name(rank), rank_name))
                ++rank;
            assert(suit < SUIT_COUNT && rank < RANK_COUNT);
            assert(seen[suit][rank]++ == 0);
            plays[trick][turn] = (Card){suit, rank};
            players[trick][turn++] = player - 1;
        } else if (sscanf(line, "Trick winner: Player %d; Team tricks: %d-%d",
                          &logged_winner, &team1, &team2) == 3) {
            assert(trick < HAND_SIZE && turn == PLAYER_COUNT);
            int winner = 0;
            for (int i = 1; i < PLAYER_COUNT; ++i) {
                Card next = plays[trick][i];
                Card best = plays[trick][winner];
                if (next.suit == best.suit ? next.rank > best.rank :
                    next.suit == game->trump_suit)
                    winner = i;
            }
            leader = players[trick][winner];
            assert(logged_winner == leader + 1);
            ++totals[leader % 2];
            assert(totals[0] == team1 && totals[1] == team2);
            ++trick;
            turn = 0;
        }
    }
    fclose(file);
    assert(deal_phase == 4 && trick == HAND_SIZE && turn == 0);
    assert(totals[0] == game->team_tricks[0] && totals[1] == game->team_tricks[1]);
    for (int i = 0; i < HAND_SIZE; ++i) {
        Suit lead = plays[i][0].suit;
        for (int j = 1; j < PLAYER_COUNT; ++j) {
            if (plays[i][j].suit == lead)
                continue;
            for (int later = i + 1; later < HAND_SIZE; ++later) {
                for (int k = 0; k < PLAYER_COUNT; ++k) {
                    if (players[later][k] == players[i][j])
                        assert(plays[later][k].suit != lead);
                }
            }
        }
    }
}

static void test_complete_matches(void)
{
    srand(2026);
    for (int match = 0; match < 20; ++match) {
        GameState game;
        init_game(&game);
        game.players[0].is_human = 0;
        int result = 0;
        int deal = 0;
        while (result == 0 && deal < 100) {
            assert(game.trump_selector == deal % PLAYER_COUNT);
            remove(LOG_FILE);
            result = deal_manager(&game);
            assert(result >= 0);
            check_deal_log(deal % PLAYER_COUNT, &game);
            ++deal;
            assert(game.deal_number == deal);
            assert(game.trump_selector == deal % PLAYER_COUNT);
            for (int player = 0; player < PLAYER_COUNT; ++player)
                assert(game.players[player].hand_count == 0);
            Card cards[HAND_SIZE];
            int count;
            assert(read_partner_cards(cards, &count) && count == 0);
        }
        assert(result == 1 || result == 2);
        assert(game.team_scores[result - 1] >= MATCH_TARGET);
    }
}

static void test_human_selection(void)
{
    Player human = {0};
    distribute_card(&human, (Card){SUIT_CLUBS, RANK_7});
    distribute_card(&human, (Card){SUIT_HEARTS, RANK_A});
    FILE *script = fopen("test-input.txt", "w");
    assert(script != NULL);
    assert(fputs("0\n2\n2\n1\n", script) >= 0);
    assert(fclose(script) == 0);
    assert(freopen("test-input.txt", "r", stdin) != NULL);
    assert(select_human_card(&human, SUIT_COUNT) == 1);
    assert(select_human_card(&human, SUIT_CLUBS) == 0);
    assert(select_human_card(&human, SUIT_CLUBS) == -1);
}

static void test_match_threshold(void)
{
    GameState game;
    init_game(&game);
    game.team_scores[0] = 9;
    assert(check_match_winner(&game) == 0);
    game.team_scores[0] = 10;
    assert(check_match_winner(&game) == 1);
    game.team_scores[0] = 9;
    game.team_scores[1] = 11;
    assert(check_match_winner(&game) == 2);
}

int main(void)
{
    test_deck();
    test_suit_counts();
    test_shuffle();
    test_distribution();
    test_valid_moves();
    test_winners();
    test_scoring();
    test_partner_and_file();
    test_partner_strategy();
    test_opponent_strategy();
    test_bad_partner_file();
    test_number_input();
    test_match_threshold();
    test_complete_matches();
    test_human_selection();
    puts("\nAll automated tests passed, including 20 complete matches.");
    return 0;
}
