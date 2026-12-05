# Omi Game Viva Guide

## Source Files

- `main.c`: main menu and match loop.
- `include/card.h` / `src/card.c`: Suit, rank, Card, deck initialization and shuffle.
- `include/player.h` / `src/player.c`: players, hands and card removal.
- `include/game.h` / `src/game.c`: deal, trick, score and match management.
- `include/strategy.h` / `src/strategy.c`: partner and opponent decisions.
- `include/file_handler.h` / `src/file_handler.c`: partner file and game log.
- `include/ui.h` / `src/ui.c`: terminal headings and display functions.
- `tests/test_game.c`: assert-based automated tests.

## Important Structures

`Card` stores a suit and rank. `Player` stores an id, name, human flag, eight-card hand and tricks. `Trick` stores up to four public cards and their player indexes. `GameState` stores match, deal, scoring, selector and trick information.

## Execution Flow

`main()` prints the menu. Start New Game calls `init_game()`, then `deal_manager()` repeatedly until 10 points. A deal resets and shuffles cards, distributes four cards, selects trump, distributes four more cards and manages eight tricks.

## Main Algorithms

### Fisher-Yates shuffle

For index i from 31 down to 1, choose j from 0 through i and swap deck[i] with deck[j]. This gives every card exactly one remaining position.

### Trump selection

The human uses validated numbered input. A computer totals rank strength for each suit among its initial four cards and chooses the strongest suit. Suit number provides a deterministic tie-break.

### Legal selection

If the player has the leading suit, the selected index must belong to that suit. Otherwise, every remaining card is legal.

### Trick winner

A trump card beats every non-trump card. Among trumps, the largest rank wins. If no trump is present, only cards matching the leading suit compete and the largest rank wins.

### Partner strategy

Player 3 reads `partner_cards.txt`, follows suit, identifies the publicly winning card and either saves a low card if the human teammate is winning or attempts the lowest winning card when an opponent wins.

### Opponent strategy

Players 2 and 4 follow suit, identify a teammate's winning position and otherwise attempt the lowest legal winning card.

### File handling

`fopen()` in write mode creates or resets the partner file. Cards are read with `fscanf()`. After play, the file is rewritten by `save_partner_cards()` or `remove_partner_card_from_file()`. Opening and corrupted-data failures return safely.

### Input

`fgets()` prevents `scanf()` buffer problems. `sscanf()` requires exactly one integer and no extra text. EOF returns a safe failure value.

## Viva Questions and Answers

1. **Why is C11 used?** It is the required standard and gives portable language/library behavior.
2. **Why use structures?** They group related card, player, trick and match data.
3. **Why use enumerations?** They give readable named suit and rank values.
4. **What is a header guard?** It prevents a header from being declared multiple times.
5. **Why separate `.c` and `.h` files?** Headers declare interfaces while source files implement them.
6. **How does Fisher-Yates work?** It swaps each deck position with a random earlier or later valid position.
7. **Why modulo 32?** Random shuffle position must stay within the deck bounds.
8. **How are cards dealt?** A deck index distributes one card per player per round.
9. **How is a duplicate prevented?** Each unique deck card is removed only by shifting the player's hand after play.
10. **How are eight cards guaranteed?** Four initial plus four remaining cards are appended with hand-count checks.
11. **How is the leading suit known?** It is set to the first card played in a trick.
12. **How is follow-suit enforced?** `is_card_legal()` checks whether the player owns the suit and whether the selection belongs to it.
13. **Can a player discard off-suit?** Yes when they have no card of the leading suit.
14. **How are cards removed?** Hand elements shift left and `hand_count` decreases.
15. **How does a trump win?** Trump-to-trump uses rank; trump beats any non-trump.
16. **Can an Ace of a non-leading suit win?** No, because only leading suit or trump is eligible.
17. **How is the trick winner found?** Scan public cards and apply trump and rank rules.
18. **How does the next leader work?** The returned winning player index becomes the next leader.
19. **What is a team?** Team 1 contains players 1 and 3; Team 2 contains 2 and 4.
20. **How are team tricks counted?** The winner's player index is mapped to even/odd team.
21. **What is a normal trump win?** The selecting team receives 1 point.
22. **What is a normal trump loss?** The opposite team receives 2 points.
23. **How does a 4-4 draw score?** No points, and `special_scoring` becomes true.
24. **How does special scoring work?** The winning team receives 2 points.
25. **When does special scoring reset?** It resets after a non-draw team wins.
26. **How does a consecutive draw work?** It leaves the special flag true.
27. **How does the match finish?** Scores are checked with `>= 10`.
28. **What is match ID information?** Timestamped separators in `game_log.txt` identify matches.
29. **Why is the log append mode used?** It preserves earlier matches.
30. **How is EOF handled?** `fgets()` returns NULL and the code exits safely.
31. **Why use `fgets()` instead of `scanf()`?** It avoids many input buffer problems.
32. **How are computer moves legal?** Strategies call legal/suit checks before selecting an index.
33. **Can computers inspect hidden hands?** No; only their own hand and public trick information are used.
34. **Why does Player 3 read a file?** It satisfies the mandatory file-based partner interaction.
35. **How is file consistency maintained?** Card removal updates both memory and the file.
36. **What does `rand()` do?** It generates random integer values for shuffle indexes.
37. **Why seed random data?** `srand()` changes the shuffle sequence between deals.
38. **What is `assert()` used for?** Tests stop on unexpected false conditions.
39. **What is `-Wall -Wextra -Wpedantic`?** It enables extra GCC/Clang diagnostics.
40. **What does the Makefile do?** It compiles source objects and defines build/run/test/clean targets.
41. **How is the trump selector rotated?** `(selector + 1) % 4`.
42. **Why do team scores differ from trick counts?** Tricks are deal information; team scores are cumulative match points.
43. **What happens if input is alphabetic?** `sscanf()` does not obtain the required integer and the prompt repeats.
44. **How is extra input rejected?** `sscanf()` is required to consume exactly one integer with no extra character.
45. **What is AddressSanitizer used for?** It detects invalid memory access and related issues.
