# Demonstration Guide

## 1. Build and Start

Run `make clean`, `make`, and `make run`. Show the main menu and explain that the executable is fully terminal based.

## 2. Main Menu

Choose `2` to display rules. Return, then choose `3` if a log already exists. Demonstrate the append-only previous log view.

## 3. Start a Match

Choose `1`. Explain that the deck is initialized and shuffled using Fisher-Yates.

## 4. Initial Distribution

Show the human's numbered initial four cards. Enter an invalid value such as 9 or text, then show that the program rejects it. Enter 1 through 4 to select trump.

## 5. Remaining Distribution

Explain that the program distributes four more cards and updates the partner file. Open `partner_cards.txt` and show its current card list if useful.

## 6. Trick Following

When prompted, demonstrate an illegal card attempt when the human holds the leading suit. Show the rejection and valid retry.

## 7. Public Trick Display

For a played trick, point out:

- Trump
- Leading suit
- Trick leader
- Every public card
- Trick winner
- Team trick counts

## 8. Computer Strategy

Explain that Player 3 reads `partner_cards.txt`, follows suit and checks whether the teammate or opponent is winning. Player 2 and Player 4 use their own hands and public trick information.

## 9. Deal Completion

At the end of eight tricks, show the 4-4 or non-draw deal result and updated cumulative scores.

## 10. Rotation

Explain that the trump selector moves to the next player after the deal.

## 11. Scoring

Demonstrate:

- 5-3 normal trump-team win: 1 point
- 3-5 trump-team loss: opponent 2 points
- 4-4: no points, special scoring next

## 12. Files

Show `partner_cards.txt` with cards and `game_log.txt` with timestamped activity. Explain that the partner file is genuinely used in the strategy.

## 13. Tests

Run `make test` and show the pass result. Explain that tests cover deck, distribution, legality, winners, scoring, file handling and match completion.

## 14. Build and Submission

Run `make clean`, `make`, and `make test` once more to show reproducible build and test behavior.
