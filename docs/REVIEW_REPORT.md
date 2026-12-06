# SE1012 Omi assignment review

## Findings and corrections

| Original finding | Correction |
|---|---|
| The first human player in a trick was sometimes required to play Clubs. The hand display said legal cards were marked but had no markers. | A trick starts without a leading suit. The first played card sets that suit, and the prompt marks individual playable cards. |
| The partner opened and read its file, then chose entirely from its live hand. Failed or malformed file operations could go unnoticed. | The partner now chooses from the validated file cards and maps the selected card back to the live hand. Both deal phases save the partner hand. Each partner play removes the exact card, with checked writes and a temporary file to preserve the previous file if a write fails. |
| Numeric prompts duplicated parsing, allowed partial processing of overlong lines and used integer conversion without range checks on the conversion itself. | A shared bounded parser rejects overflow and trailing characters, consumes overlong lines and handles EOF. |
| Strategy and game logic duplicated winner selection. Some helpers were unused or stubs, and fallback logic could read an unchecked hand index. | One winner scan serves the game and both computer strategies. An invalid move stops the deal before accessing the hand. Removed unused helpers, fields and includes. |
| Deal scoring logic was duplicated, and the deal result display was unused. | One scoring function handles normal wins and draws, retains the special flag across consecutive draws and clears it after a decisive deal. The terminal shows the points and cumulative scores after each deal. |
| The random generator was reseeded after each deal shuffle. | Seed once at program start and use successive random values for the shuffles. Tests can supply a deterministic seed. |
| An early exit left a match without a closing log record. Tests and `make clean` could delete files from real games. | Log early exits, report log write failures, run tests in an isolated directory and only remove build outputs on clean. |
| Some items in the old test table were untested or did not match the assertions. | Added tests for actual strategy calls, numeric boundaries, malformed files, match completion, live rotation, logged play order, follow-suit and trick results. |

The file review covered `main.c`, all six game modules and companion headers, the build and ignore rules, the test source and test scenarios, and the README and study guides. The implementation uses fixed arrays and the standard C library, with POSIX file replacement and temporary-file functions available on the target platforms. The terminal and game logic assume one match per working directory.

## Originality and attribution

The repository history records the baseline game modules and subsequent tests and documentation as separate commits. The manual review covered each C source/header, comments and documentation. It included public searches for distinctive identifiers and strings. These checks found no verified unattributed source match and identified no imported third-party source or vendored dependency requiring a license notice. Generic names, C library patterns and the familiar swap loop can resemble other code. The README credits Fisher–Yates as the algorithm in use. This review used coding assistance and manual inspection. No Turnitin, MOSS, JPlag or institutional corpus check was run.

## Official specification verification

Reviewed all five pages of the 2026 assignment specification, including the rubric. The code deals four cards per player, records the trump choice, then deals the remaining four. Player 1 selects and leads the first deal, then selectors rotate in turn order. Within each deal, trick winners lead next. The partner reads, chooses from and updates its card file. Normal deals award one point to a winning trump team or two to its opponents if they win. A decisive special deal awards two points to either winning team. Both dealing phases are now logged alongside the trump choice, plays, trick winners, deal outcomes, score changes and final match result.

Three cases need an implementation choice. The current trump selector opens later deals because the specification names only the first deal's leader. Consecutive draws are scoreless and restart the special-deal condition. Since a two-point award can take a score from 9 to 11, the match ends at 10 or more and preserves the actual total.

The specification calls for a Linux environment, a personal GitHub repository with meaningful commits, and a source ZIP with relevant text files for CourseWeb. The archive includes the build file, required sources and headers, README and test files. Runtime files and study guides stay outside the archive. Execution was verified on macOS, with Linux execution outstanding. The rubric rewards meaningful daily commits. Existing commits retain their actual dates.

## Rubric estimate

These estimates use the nine criteria in the official rubric. Demonstration and viva marks depend on the in-person assessment.

| Criterion | Estimate | Evidence and remaining verification |
|---|---:|---|
| Card Deck Setup and Data Management | 10/10 | Four suits, eight ranks, 32 unique cards, shuffle preservation and the two deal phases are covered. |
| Game Logic and Trick Management | 9/10 | Legal plays, trump priorities, trick leaders, selector rotation, draws and match thresholds are covered. The three implementation choices are documented above. |
| Computer Strategy and Decision-Making | 9/10 | Legal team-aware play and independent opponent leads are covered. The strategies are heuristic and use no play lookahead. |
| File Handling and Results | 9/10 | File-backed partner play, checked updates, scores and match logging are covered. Match log write failures produce a terminal warning. |
| Demonstration | 8/10 provisional | An interactive smoke test completed a match. The student's live explanation and demonstration determine the mark. |
| Viva | 15/20 provisional | The guide covers the implementation and likely questions. The student's ability to explain and modify the code determines the mark. |
| Code Structure and Standards | 9/10 | Modular strict build and sanitizer run passed on macOS. Linux execution is unverified. |
| User Experience | 9/10 | Clear menu, marked plays, input retries, ongoing scores and winner, verified in the terminal. |
| GitHub Repository | 9/10 | Tracked source, organized folders and meaningful commits. Daily frequency is assessed from the existing history. |

Estimated implementation marks are **64/70**. A demonstration of 8/10 and a viva of 15/20 would bring the indicative total to **87/100**.

## Verification and submission

See [test cases](../tests/TEST_CASES.md) for observed build, sanitizer and match results. Review changes are grouped into the gameplay/test commit, the documentation commit and the official-specification follow-up. The submission archive is `submission.zip` in the repository root. It contains the source, headers, build file, README, automated tests and test cases. The demonstration guide, viva guide and this report are study materials kept in the repository. The package assumes the runtime partner card file and match log can be generated on first play.

Before the viva, trace the two deal phases and one full trick in the debugger or on paper. Be ready to explain the array bounds, the file-to-hand index mapping, a discarded off-suit Ace, and how a draw changes the next decisive deal.
