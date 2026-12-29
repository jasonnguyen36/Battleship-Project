# Battleship Bot (LowkeyEvil)

A C++17 bot that plays complete games of Battleship on its own, either offline or over TCP against a game server. You choose the opponent, board size and strategy, then watch the match live in the terminal or in a Raylib window.

![The graphical view during a match, with ships drawn as chickens](docs/screenshot.png)

*The graphical view during a match. Ships are chickens, and hits are nets.*

Built by a team of five for EC327 (Introduction to Software Engineering) at Boston University, Fall 2026.

## Highlights

- **Smart targeting:** clears a 10x10 board in 58 shots on average, compared with 95 for random firing
- **TCP client** for a line-based game protocol, with checks for malformed or unexpected messages
- **Two live displays:** an ASCII terminal view and a Raylib graphical view
- **Three ways to save games:** in memory, in a local file, or through a REST API
- **Unit tests** with GoogleTest, run by GitHub Actions on every pull request

## How the bot plays

1. **Hunt:** fire along a spiral from the center of the board, using only one color of the checkerboard. Every ship covers at least two cells in a row, so it can't hide from this pattern.
2. **Target:** after a hit, try the neighboring cells. Once two hits line up, fire at the ends of that line until the ship sinks.
3. **Return to hunting** when there are no unsunk hits left to follow.

### Results

Shots needed to sink all five ships (lengths 5, 4, 3, 3, 2) on a 10x10 board. Both strategies played the same 10,000 randomly placed fleets.

| Strategy | Average | Median |
|---|---|---|
| Random | 95.3 | 97 |
| Smart | **58.4** | **58** |

## Design

The engine only talks to abstract interfaces, so any opponent, display, strategy or storage type can be swapped without changing it. `engine/main.cpp` is the only place that picks the concrete classes.

| Interface | Implementations |
|---|---|
| `Match` (opponent) | `PracticeMatch`, `RemoteMatch` |
| `GameView` (display) | `AsciiView`, `GraphicalView` |
| `TargetingPolicy` | `RandomTargeting`, `SmartTargeting` |
| `PlacementPolicy` | `RandomPlace`, `smartPlace` |
| `Store<T>` (saved games) | `InMemoryStore`, `LocalStore`, `CloudStore` |

```
engine/     game engine, strategies, networking, storage, terminal view
ui/         Raylib graphical view
tests/      GoogleTest unit tests
provided/   course starter code: interfaces, TCP line client, practice opponent
```

## Build and run

You need CMake 3.16+, a C++17 compiler and an internet connection for the first build. CMake downloads Raylib, GoogleTest, nlohmann/json and cpp-httplib.

```bash
cmake -S . -B build
cmake --build build
./build/battleship
```

Press Enter at each prompt to accept the default, which plays an offline 5x5 practice match in the terminal. Answer `y` to "Use graphics?" for the Raylib window, and `smart` to "Strategy" for the stronger bot.

On Linux, Raylib needs the X11 development packages. If CMake doesn't find X11, it builds the terminal version only.

**Play over TCP on your own machine:** start the course server (needs Java), then run the bot in a second terminal and choose `local`.

```bash
java -jar provided/battleship-server.jar
```

**Run the tests:**

```bash
ctest --test-dir build --output-on-failure
```

## Team

| Member | Main areas |
|---|---|
| [Jason Nguyen](https://github.com/jasonnguyen36) | Terminal view, graphical view |
| [Rphasical](https://github.com/Rphasical) | Game engine, TCP client, in-memory and cloud storage |
| [CodyPho](https://github.com/CodyPho) | Ship placement, local file storage |
| [jgutam](https://github.com/jgutam) | Smart targeting |
| [Bernardo-Godinho](https://github.com/Bernardo-Godinho) | Random targeting |

The course supplied the code in `provided/`. The graphical view in `ui/` was built by directing an AI coding agent, which the assignment allowed only in that folder. The code in `engine/` and `tests/` was written by hand.
