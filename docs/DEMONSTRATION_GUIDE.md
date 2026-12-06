# Demonstration guide

1. Run `make clean`, `make` and `make test`. Explain what the tests verify, including replay of logged tricks from computer-played matches.
2. Run `make run` and open **View Game Rules**. Point out the teams, eight tricks per deal and the match target of 10 points.
3. Start a match. Show the four initial human cards. Try a letter or out-of-range trump number, then choose a trump suit. If you open `partner_cards.txt` in a second terminal, it has four entries before selection and eight before the first play.
4. When leading, show that every card is marked with an asterisk. When following with the leading suit in hand, try an unmarked card, then retry with a marked card.
5. Explain how trump and suit determine a trick winner. Point out that the winner leads the next trick. Use the partner file and the public plays to explain one computer decision.
6. At the end of the deal, show trick totals, points awarded and cumulative scores. Explain the draw flag and selector rotation using the rules and test cases if a draw does not occur live.
7. Finish the match. Show the winner and the two scores. From the menu, open **View Previous Game Log** and find the match header, trump choices, tricks and winner.
