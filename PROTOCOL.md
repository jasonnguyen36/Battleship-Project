# EC327 Battleship Wire Protocol — v1

The contract between your client and the game server. The server we host and
the jar you run locally are the same program at different addresses: `local`
and `server` are one `RemoteMatch` configured differently.

Every message is one line of space-delimited tokens, parseable with the
provided `split()` and a `std::vector<std::string>` — nothing nested, nothing
binary, no JSON.

## 1. Conventions

- Transport: TCP, port **32700**. One line = one message, terminated by `\n`.
- **Addresses.** The hosted server is `battleship.ed-bu.com`: game protocol at
  `battleship.ed-bu.com:32700`, cloud store at `http://battleship.ed-bu.com:32780/api/v1` (§9).
  The local jar serves the same two ports on `localhost`.
- Tokens are separated by single spaces. First token is the command, always uppercase.
- Coordinates are 0-indexed integers: `x` = column, `y` = row.
- The protocol is versioned in the handshake (`HELLO v1 ...`). The server never sends
  a command not listed here under v1; unknown client commands get `ERROR BAD_COMMAND`.
- The server is authoritative: it validates every placement and shot, and it never
  reveals opponent ship positions — only shot outcomes.

## 2. Session

```
C: HELLO v1 <token>
S: WELCOME <your-team-name>
```

`<token>` is your team token. The local jar accepts any non-blank token,
including the literal `local`; the hosted server accepts exactly your team's.
Failure: `ERROR AUTH <reason>`, then the server closes the connection.

## 3. Matchmaking

```
C: PLAY BOT <bot-name> [BOARD <w> <h>]     # staff-random, staff-hunter, ...
```

v1 plays staff bots only; `PLAY RANKED` and `PLAY VS <team>` are reserved for v2.

**The board size is the client's choice.** Your user picks it at launch; you pass
it here. Omit `BOARD` and you get the default, 10x10. Valid sizes are 5x5 through
20x20; anything else is `ERROR INVALID_BOARD`. The board must be square.

The server picks the fleet to match the board, because the standard five ships do
not fit on a small one. Expect `5 4 3 3 2` at 10x10 and a shorter fleet below that.

Server response when a match is found:

```
S: MATCH <game-id> <opponent-name>
S: CONFIG <game-id> BOARD <w> <h> FLEET <len> [<len> ...]
```

Example: `CONFIG g_0042 BOARD 10 10 FLEET 5 4 3 3 2`

CONFIG is the server confirming the match it actually set up, and it is the
authority: read the board and fleet from it rather than assuming you got what
you asked for.

## 4. Placement

One ship per line; the server validates each (in bounds, no overlap, length belongs
to the not-yet-placed fleet):

```
C: PLACE <length> <x> <y> <H|V>      # (x,y) = topmost/leftmost cell
S: OK                                 # or: ERROR INVALID_PLACEMENT <reason>
C: ...                                # repeat until the full fleet is placed
C: READY
S: BEGIN <game-id>                    # sent once both players are READY
```

A rejected `PLACE` is still owed: fix the line and send it again.

## 5. Turn loop

The client is purely reactive after BEGIN: read events, respond only to `YOUR_TURN`.

```
S: YOUR_TURN                          # fire exactly one shot
C: FIRE <x> <y>
S: RESULT <x> <y> <MISS|HIT|SUNK <len>>
```

One shot per turn, always. When the opponent fires at you, one line per shot:

```
S: INCOMING <x> <y> <MISS|HIT|SUNK <len>>
```

## 6. Game end

```
S: GAMEOVER <WIN|LOSS> <reason>
```

Reasons: `ALL_SHIPS_SUNK`, `TIMEOUT`, `OPPONENT_LEFT`, `FORFEIT`,
`PROTOCOL_VIOLATION`. After GAMEOVER the client may start a new match (§3)
or disconnect.

## 7. Errors and timeouts

```
S: ERROR <code> <free text ...>
```

Codes: `AUTH`, `BAD_COMMAND`, `INVALID_BOARD` (requested size out of range),
`INVALID_PLACEMENT`, `NOT_YOUR_TURN`, `ILLEGAL_SHOT`
(out of bounds or repeated cell), `TIMEOUT`.

**The turn clock is a liveness timeout, not a thinking budget.** It exists to
reclaim a connection whose client has died, not to decide how long your bot may
take. Pause between turns for as long as you like — a game paced for a
projector is the point of having one.

Clocks: 120 s for the placement phase and 120 s per turn on the hosted server,
several minutes on the local jar. A blown clock forfeits (`GAMEOVER LOSS TIMEOUT`).

All timing lives server-side so client code stays synchronous — blocking reads,
no threads, no chrono.

## 8. Example transcript

A complete 5×5 game, `FLEET 3 2`, vs `staff-random`.

```
C: HELLO v1 local
S: WELCOME blue-lobsters
C: PLAY BOT staff-random BOARD 5 5
S: MATCH g_0001 staff-random
S: CONFIG g_0001 BOARD 5 5 FLEET 3 2
C: PLACE 3 0 0 H
S: OK
C: PLACE 2 2 3 V
S: OK
C: READY
S: BEGIN g_0001
S: YOUR_TURN
C: FIRE 2 2
S: RESULT 2 2 MISS
S: INCOMING 0 0 HIT
S: YOUR_TURN
C: FIRE 1 3
S: RESULT 1 3 HIT
S: INCOMING 4 4 MISS
S: YOUR_TURN
C: FIRE 1 4
S: RESULT 1 4 SUNK 2
S: INCOMING 1 0 HIT
S: YOUR_TURN
C: FIRE 3 1
S: RESULT 3 1 HIT
S: INCOMING 2 0 SUNK 3
S: YOUR_TURN
C: FIRE 3 2
S: RESULT 3 2 HIT
S: INCOMING 3 3 MISS
S: YOUR_TURN
C: FIRE 3 0
S: RESULT 3 0 SUNK 3
S: GAMEOVER WIN ALL_SHIPS_SUNK
```

## 9. Cloud store REST API

Plain HTTP on port **32780** — no TLS. (No CA issues a certificate for a bare
IP, and client-side TLS is where header-only HTTP libraries stop being
header-only; the token already travels in clear on the game port.) This is the
backend for the `Store<T>` CloudStore implementation — the one place
third-party HTTP/JSON libraries are allowed and expected. REST verbs map
one-to-one onto the `Store<T>` interface.

- Base path: `/api/v1` on port 32780 — hosted and local addresses in §1. The
  local jar serving it too is what lets offline development cover all three
  store implementations.
- Auth: `Authorization: Bearer <token>` — the same team token; records are
  namespaced per group (you can never see or touch another group's data).
  Missing or unknown token → `401`.
- Rate limit: 60 requests/minute per group → `429 Too Many Requests`.

| `Store<T>` method | HTTP |
|---|---|
| `put(id, record)` | `PUT /games/{id}` or `PUT /profiles/{id}` (JSON body) → 204 |
| `get(id, out)` | `GET /games/{id}` → 200 JSON, 404 → `NotFound` |
| `getAll(out)` | `GET /games` / `GET /profiles` → JSON array |
| `remove(id)` | `DELETE /games/{id}` → 204, 404 → `NotFound` |

GameRecord JSON schema (mirrors `game_types.h` — field names match exactly):

```json
{
  "gameId": "g_0001",
  "player": "Ada Lovelace",
  "opponent": "staff-random",
  "config": {"boardWidth": 5, "boardHeight": 5, "fleetLengths": [3, 2]},
  "myFleet": [{"length": 3, "origin": {"x": 0, "y": 0}, "horizontal": true}],
  "shots": [{"turn": 1, "mine": true, "target": {"x": 2, "y": 2},
             "outcome": "MISS", "sunkLength": 0}],
  "outcome": "WIN",
  "endReason": "ALL_SHIPS_SUNK"
}
```

PlayerProfile: `{"name": "...", "wins": 0, "losses": 0, "shotsFired": 0, "shotsHit": 0}`.

Fine print:

- Ids are 1–64 characters from `[A-Za-z0-9_-]`; anything else → `400`. Game ids
  already fit. A player name ("Ada Lovelace") does not — derive the profile id
  from it (e.g. map every other character to `_`), exactly as a `LocalFileStore`
  must when it turns a name into a filename. The name itself, spaces and all,
  lives in the record body.
- A `PUT` body must be a single well-formed JSON object (not an array, not bare
  text) → `400` otherwise, and at most 256 KB → `413`.
- Every error response is JSON too: `{"error": "<what went wrong>"}`, so one
  content type covers everything the API ever sends.

## 10. Reserved for v2 (not in scope now)

- `PLAY RANKED` (ranked queue) and `PLAY VS <team>` (friendly team-vs-team).
- `SPECTATE <game-id>` live spectating streams.
- Server-initiated tournament pairing commands.
