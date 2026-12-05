# SE1012 Omi Game Implementation

## Assignment Introduction

This project implements the traditional four-player Omi card game for SLIIT module SE1012 Programming Methodology. It is a C11 command-line program designed for beginners to read, understand, compile and demonstrate.

## Game Description

There are four players: the human, two computer opponents and one computer partner. Players 1 and 3 form Team 1; players 2 and 4 form Team 2. The deck has 32 cards: ranks 7 through Ace in Clubs, Diamonds, Hearts and Spades.

## Game Rules

- Each deal starts by giving four cards to every player.
- The trump selector chooses trump from the initial four cards.
- Four more cards are dealt, giving every player eight cards.
- A deal has eight tricks.
- A player must follow the leading suit while holding a card of that suit.
- Trump cards win against non-trump cards. The highest trump wins when trumps are used.
- Otherwise, the highest card of the leading suit wins. Other suits cannot win.
- The trick winner leads the next trick.
- The trump selector rotates Player 1 to Player 4 and back.
- Team 1 or Team 2 reaches 10 or more points to win the match.

## Scoring

- If the trump-selecting team wins a normal deal, it receives 1 point.
- If it loses, the opposing team receives 2 points.
- A 4-4 trick draw gives no points and activates special scoring.
- During special scoring, the winner of a non-draw deal receives 2 points, regardless of which team selected trump.
- Consecutive draws keep special scoring active until a team wins a deal.

## Features

- C11 modular source layout
- Standard 32-card Fisher-Yates shuffle
- Human and computer trump selection
- Strict human card validation
- Partner and opponent strategies
- Mandatory partner card file interaction
- Append-only match log
- Main menu, rules view and previous-log view
- Automated tests and focused documentation

## System Requirements

- GCC or Clang
- A standard C11 terminal environment
- Linux or macOS
- `make`

## Project Structure

```text
omi-game/
  main.c
  Makefile
  include/
  src/
  tests/
  docs/
  partner_cards.txt
  game_log.txt
```

## Compilation

```bash
make
```

Run:

```bash
make run
```

Test:

```bash
make test
```

Clean:

```bash
make clean
```

Sanitizer example:

```bash
cc -std=c11 -Wall -Wextra -Wpedantic -fsanitize=address,undefined \
  -Iinclude tests/test_game.c src/card.c src/player.c src/strategy.c \
  src/file_handler.c src/game.c src/ui.c -o tests/test_game
./tests/test_game
```

## Computer Strategies

Both computer types follow suit. They identify the player winning the public trick and try to use the lowest winning legal card when appropriate. The partner reduces wasting strong cards when its teammate is winning. Opponents do the same while protecting high cards against an already winning teammate. Leading tricks uses a simple deterministic choice.

## Partner File Handling

`partner_cards.txt` is reset at each deal and initially contains Player 3's first four cards. It is rewritten after the remaining four cards are distributed. The partner reads this file before every move and the file is rewritten after that move. This keeps file and in-memory card state synchronized.

## Assumptions

- Player 1 leads deal 1.
- For later deals, the trump selector from that deal leads the first trick.
- Suit names are entered by number in the command-line interface.
- Random shuffling uses the C standard library `rand()`.

## Example Terminal Output

```text
--- Trick 1 of 8 ---
Trump: Spades | Leader: Human Player
Human Player plays Ace of Hearts.
Computer Opponent 1 plays K of Clubs.
Computer Partner plays 10 of Hearts.
Computer Opponent 2 plays 7 of Spades.
Trick winner: Computer Opponent 2 (Team 2)
```

## Submission Checklist

- Core card and player structures: `include/card.h`, `include/player.h`
- Trick and scoring logic: `include/game.h`, `src/game.c`
- Computer decisions: `include/strategy.h`, `src/strategy.c`
- Partner file and log handling: `include/file_handler.h`, `src/file_handler.c`
- Terminal interface: `include/ui.h`, `src/ui.c`
- Automated tests: `tests/test_game.c`
- Test evidence: `tests/TEST_CASES.md`
- Demonstration guide: `docs/DEMONSTRATION_GUIDE.md`
