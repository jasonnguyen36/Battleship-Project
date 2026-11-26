# Battleship (Chicken Catcher) graphical view
Copy these files into the existing repository's ui/ directory (keep the staff README). No engine, tests, provided or root CMake files are changed.

## Standalone native preview
From repository root, run `cmake -S ui -B build-chicken` then `cmake --build build-chicken --config Release`. Run `./build-chicken/chicken_preview` on Unix or `build-chicken\Release\chicken_preview.exe` for Visual Studio generators. Raylib 5.5 is located locally or downloaded by CMake; a working C/C++ toolchain and platform graphics dependencies are needed. H toggles heatmap when data is supplied; close the window to exit. The preview is a scripted UI fixture, not a real bot. Alternatively open preview.html in a browser, and click Play preview.

## Integration notes
GraphicalView implements GameView. It consumes only supplied snapshots and events, and uses no enemy fleet metadata. The provided BoardSnapshot does not carry ship identities: for distinct own breeds, the human-written composition/integration code must call setOwnFleet with the actual own placements after onMatchStart. Without that, white is the fallback. More than five flocks repeat colors. Enemy hits use nets only; cells marked Sunk reveal a neutral white chicken beneath the net. Enemy breed identity is not supplied by BoardSnapshot, so no enemy ship identity is inferred. The UI counts attempts from ShotResult, including Sunk as a hit; the denominator is the configured fleet count. Optional heat values come from onHeatmap, not a generated targeting algorithm. Turn delay applies after own ShotResult; avoid a second delay in the engine. The native renderer is callback-driven and may be unresponsive during blocking engine operations. The caller can invoke holdOpen after the match if desired. Root build integration is left to the team; the standalone CMake file is not a replacement for root CMake. No actual match was run in this environment. Raylib was unavailable and network fetch failed.


## Reading the source for the oral exam

1. Start with `graphical_view.h`: the class inherits `GameView`, caches snapshots, and declares callbacks.
2. Read `onMatchStart`, `onBoards` and `onEvent` in `graphical_view.cpp`: the engine calls these methods to supply data. The UI does not choose shots or determine hits.
3. Read `render`: it draws the title, both boards, sidebar and event log. The local `board` lambda draws one board at a time.
4. Read `hen` and `net`: these are drawing helpers, not game logic. A 16-by-16 character pattern describes the sprite; five palettes give friendly flocks distinct colors. Nets are drawn on top. Enemy chickens appear only on cells marked `Sunk`.
5. Read `setOwnFleet`: it maps friendly placement indices to cell colors; the composition code supplies those placements.
6. Read `preview.cpp` last: it supplies fixed snapshots and scripted events purely to demonstrate the view. The HTML preview is a separate browser-only simulation. Neither is the actual bot.

This annotated revision retains the original C++ tokens apart from whitespace and comments. The browser script was reformatted and syntax-checked. Native Raylib compilation and live engine integration remain unverified.
