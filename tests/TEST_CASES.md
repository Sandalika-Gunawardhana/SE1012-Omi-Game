# Test cases and results

The original test program printed a count of 27 scenarios. This revision reports the verified number of complete matches and documents the assertions by behaviour.

| Area | Setup and expected result | Observed |
|---|---|---|
| Deck and shuffle | Build all suit and rank combinations. Count eight per suit and check that a seeded shuffle contains every card once. | Passed |
| Dealing | Run the two deal phases and check four then eight cards per player, with distinct cards across hands. The match replay also checks all 32 plays for duplicates. | Passed |
| Leading and following | Accept any in-range card on the first play. Reject out-of-range choices and off-suit cards when the player holds the led suit. Allow off-suit cards when void. | Passed |
| Human prompts | Feed text, trailing text, out-of-range integers, integer overflow, an overlong line and EOF. Enter an off-suit card as the leader and retry an illegal off-suit choice as the follower. | Passed |
| Trick outcomes | Check higher leading cards, trump over non-trump, higher trump over lower trump, and an off-suit Ace that cannot win. | Passed |
| Computer choices | Check high opponent lead, low legal play when a teammate is ahead, cheapest winning follow, legal play ahead of an off-suit trump, and a four-card trump choice. | Passed |
| Partner file | Save, reload and remove a card. Verify that reordering legitimate file cards changes the partner's lead and that missing hand members, duplicates, bad suit/rank values, overflow, truncated rows and excess cards are rejected. | Passed |
| Match scoring | Verify 1 and 2 points in normal deals, consecutive draws without points, special scoring followed by reset, and the thresholds at 9, 10 and 11. | Passed |
| Complete-match replay | Run 20 fixed-seed computer-only matches through the regular deal and trick code. Read the log to verify the four-card deal, trump choice and eight-card deal occur in order. Check the recorded trump suit, clockwise turns, rotating selectors, trick winners, next leaders, per-trick totals and follow-suit legality. Verify empty hands and partner file after each deal and a winner reaching the target each match. | Passed |
| Interactive terminal | Play a complete match through the menu using a pseudo-terminal. Verify invalid menu, trump and card input, four and eight entries in the partner file at the two deal stages, terminal winner, empty final partner file, log view and exit. | Passed under sanitizers |

## Reproduce the automated run

Verified on macOS arm64 with Apple Clang 21.0.0. The strict build with warnings treated as errors and the AddressSanitizer and UndefinedBehaviorSanitizer build both passed. Linux execution was unavailable during this review.

```sh
make clean
make CFLAGS='-std=c11 -Wall -Wextra -Wpedantic -Werror' all test

make clean
make CFLAGS='-std=c11 -Wall -Wextra -Wpedantic -Werror -g -fsanitize=address,undefined -fno-omit-frame-pointer' all test
```

`make test` creates a temporary working directory so the test log and partner cards are separate from game files.
