# SE1012 Omi Game

A terminal version of Omi for the SLIIT Programming Methodology assignment. Player 1 is human and Player 3 is the computer partner. They form Team 1. Computer Players 2 and 4 form Team 2.

## Build and run

Use a C11 compiler such as Clang or GCC and `make` on macOS or Linux.

```sh
make
make run
make test
```

Choose **Start New Game** from the menu or read **View Game Rules** first. Enter the number beside a card to play it. An asterisk marks each playable card. The menu can also display previous match logs.

## Rules and scoring

Each deal uses a shuffled deck of 32 cards, from 7 through Ace in four suits. Everyone receives four cards before the selector chooses trump, then four more cards. The selector rotates from Player 1 to Player 4 and leads the first trick of their deal. The winner of each trick leads the next.

Players must follow the first card's suit when they can. A player without that suit may play any card. The highest trump wins if a trump was played. Otherwise, the highest card of the leading suit wins.

| Deal result | Points |
|---|---|
| Normal deal won by the trump team | 1 to that team |
| Normal deal won by the other team | 2 to the other team |
| Four tricks each | 0. Special scoring stays active until the next decisive deal |
| Decisive deal under special scoring | 2 to the winner, then return to normal scoring |

The match ends when a team reaches 10 points or more.

The official SE1012 specification fixes Player 1 as the first leader of the first deal and leaves later opening leaders unspecified. This implementation uses the current trump selector. The specification awards two points to the winner of the deal after a draw. When that deal also draws, special scoring carries over to the next deal with a winner. A jump from 9 to 11 points counts as reaching the 10-point target.

## Computer play and files

The computer chooses trump by adding the rank values for each suit in its first four cards. When following, a computer player saves strong cards if its teammate is winning. Otherwise, it tries the lowest legal card that beats the current winner. If it cannot win, it plays the lowest legal card. When leading, the partner starts with the lowest card of the first suit in its file and an opponent leads with its highest card.

The program writes Player 3's first four cards to `partner_cards.txt`, replaces them with the eight-card hand after trump is chosen, and reads the file for each partner decision. The selected card is removed from the file and the in-memory hand. A missing or invalid partner file during play stops the deal with a message. The file is empty after a completed deal.

`game_log.txt` records match start, both dealing phases, trump selections, every played card, trick winners, scoring and the match result or early exit. Both files are created in the working directory. Run each concurrent match from a separate directory so it has its own files. Tests use a temporary working directory. `make clean` removes build products and preserves play logs.

The deck uses the [Fisher–Yates shuffle described by NIST](https://xlinux.nist.gov/dads/HTML/fisherYatesShuffle.html). See the [test cases](tests/TEST_CASES.md), [demonstration guide](docs/DEMONSTRATION_GUIDE.md), and [viva guide](docs/VIVA_GUIDE.md) for verification and walkthroughs.
