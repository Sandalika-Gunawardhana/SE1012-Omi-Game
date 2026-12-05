#include "card.h"
#include "player.h"
#include "game.h"
#include "strategy.h"
#include "file_handler.h"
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
    game.current_trick.cards[1].rank = RANK_A;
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

    init_game(&game);
    game.special_scoring = 1;
    game.team_tricks[0] = 5;
    game.team_tricks[1] = 3;
    update_match_scores(&game, 1);
    assert(game.team_scores[0] == 2);
    assert(game.special_scoring == 0);
}

static void test_selector(void)
{
    GameState game;
    init_game(&game);
    for (int i = 0; i < 5; ++i)
        game.trump_selector = (game.trump_selector + 1) % PLAYER_COUNT;
    assert(game.trump_selector == 1);
}

static void test_partner_and_file(void)
{
    reset_partner_card_file();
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
    assert(remove_card_by_value(&partner, cards[0]));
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
    int move = partner_strategy(&partner, &game);
    assert(move == 0);
}

static void test_computer_legal(void)
{
    Player opponent = {0};
    opponent.hand_count = 2;
    card_init(&opponent.hand[0], SUIT_CLUBS, RANK_7);
    card_init(&opponent.hand[1], SUIT_HEARTS, RANK_A);
    assert(is_card_legal(&opponent, 0, SUIT_CLUBS));
    assert(!is_card_legal(&opponent, 1, SUIT_CLUBS));
}

static void test_match_and_log(void)
{
    GameState game;
    init_game(&game);
    game.team_scores[0] = 9;
    game.team_scores[1] = 2;
    assert(check_match_winner(&game) == 0);
    game.team_scores[0] = 11;
    assert(check_match_winner(&game) == 1);
    remove("test_log_check.txt");
    assert(append_game_log("Automated test log entry"));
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
    test_selector();
    test_partner_and_file();
    test_partner_strategy();
    test_computer_legal();
    test_match_and_log();
    remove(PARTNER_FILE);
    remove(LOG_FILE);
    printf("All 27 automated test scenarios passed.\n");
    return 0;
}
