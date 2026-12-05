# Automated Test Cases

All cases were run using `make test`. The last clean run passed every assert and printed `All 27 automated test scenarios passed.` Sanitizers also passed with AddressSanitizer and UndefinedBehaviorSanitizer.

| ID | Description | Input / setup | Expected result | Actual result | Status |
|---|---|---|---|---|---|
| TC-01 | Deck size | Initialize 32 cards | Exactly 32 cards | 32 cards | PASS |
| TC-02 | Four suits exist | Initialize deck | Four suits | Four suits | PASS |
| TC-03 | Suit uniqueness | Initialize deck | No duplicate card | No duplicates | PASS |
| TC-04 | Clubs count | Count Clubs | 8 | 8 | PASS |
| TC-05 | Diamonds count | Count Diamonds | 8 | 8 | PASS |
| TC-06 | Hearts count | Count Hearts | 8 | 8 | PASS |
| TC-07 | Spades count | Count Spades | 8 | 8 | PASS |
| TC-08 | Shuffle preservation | Fixed seed, shuffle | All 32 unique cards remain | All 32 unique cards remain | PASS |
| TC-09 | Initial distribution | Reset and first deal | 4 cards per player | 4 cards per player | PASS |
| TC-10 | Final distribution | Remaining 16 cards | 8 cards per player | 8 cards per player | PASS |
| TC-11 | No cross-player duplicates | Inspect all hands | Every card unique | Every card unique | PASS |
| TC-12 | Illegal suit rejected | Heart selected while Club led | Rejected | Rejected | PASS |
| TC-13 | Leading suit accepted | Club selected while Club led | Accepted | Accepted | PASS |
| TC-14 | Off-suit allowed without lead suit | Diamond selected while Club led | Accepted | Accepted | PASS |
| TC-15 | Invalid human index | Index out of range | Rejected by UI logic | Rejected | PASS |
| TC-16 | Highest lead suit wins | K of Hearts vs 9 of Hearts | K wins | K wins | PASS |
| TC-17 | Trump beats non-trump | 7 of Spades vs K of Hearts | Spade wins | Spade wins | PASS |
| TC-18 | Highest trump wins | J of Spades vs 7 of Spades | J wins | J wins | PASS |
| TC-19 | Different suit cannot win | Ace of Clubs vs Hearts lead | Heart or Hearts winner wins | Leader wins | PASS |
| TC-20 | Trick winner player index | Deterministic trick cards | Winning player returned | Winning player returned | PASS |
| TC-21 | Trump-team normal win | 5-3 for trump team | 1 point | 1 point | PASS |
| TC-22 | Trump-team normal loss | 3-5 against trump team | 2 points opponent | 2 points opponent | PASS |
| TC-23 | 4-4 draw | Equal trick counts | No points, special set | No points, special set | PASS |
| TC-24 | Special win | Special deal 5-3 | 2 points | 2 points | PASS |
| TC-25 | Consecutive draw | Draw while special set | Special remains set | Special remains set | PASS |
| TC-26 | Trump selector rotation | Rotate five times | Returns to initial | Returns to initial | PASS |
| TC-27 | Partner file, strategy, log and match | File and 10+ scoring checks | File update, legal strategy, log, match winner work | All passed | PASS |
