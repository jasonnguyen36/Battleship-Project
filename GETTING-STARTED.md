# Getting started

The full assignment — teams, requirements, rules, AI policy, and how you are
graded — is in [`README.md`](README.md) next to this file.  Read that first.
This is the short version you need on day one, once your team repo exists.

## Build it

```
cmake -S . -B build
cmake --build build
./build/battleship
ctest --test-dir build --output-on-failure
```

That works on a fresh clone, before you have written anything.  If it does
not, say so in your team Slack channel before you do anything else — a broken
toolchain on day one is a staff problem.

## What is here

```
provided/   staff code — do not modify
engine/     BY HAND — no AI.  The project lives here.
tests/      BY HAND — no AI.
ui/         AGENT ZONE — AI coding agents permitted.
```

Each of `engine/`, `tests/`, and `ui/` has a README explaining what belongs in
it and what the rules are there.  Read all three; the directory you are in
determines whether you may use an agent.

## Where to start

1. Read the three interfaces in `provided/`: `store.h`, `match.h`,
   `game_view.h`.  They are short, they are commented, and you may not change
   them.  Everything you build plugs into one of them.
2. Read `provided/game_types.h` for the value types they pass around, and note
   the conventions that hold everywhere.  No exceptions: anything that can fail
   returns a `Status` you are expected to check, and its answer comes back
   through an out-parameter.  A function that cannot fail just returns its
   value, like `split()` and `statusName()` do; do not use an out-parameter
   where a plain return would do.
3. Build a first working slice — in-memory store, the provided practice opponent, terminal
   view, a bot that plays legally and badly — and wire it together in
   `engine/main.cpp`.  Get that running end to end before you make any single
   piece good.

## Working in this repo

`main` is protected.  All work goes through a pull request with at least one
teammate's approval and green CI.  Every PR that adds by-hand code adds tests
for it.

If staff fix something in the baseline mid-project, pull it rather than copying
files by hand:

```
git remote add baseline git@github.com:BU-EC327-Fall2026/group-projects.git
git pull baseline main
```

Run the first line once.  We announce baseline updates in Slack.

A pull will also bring along the assignment `README.md` and the `teams/`
roster, since your repo was seeded from the same place the assignment
lives.  That is expected — ignore them.
