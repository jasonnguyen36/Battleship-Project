#include "graphical_view.h"
#include <raylib.h>
#include <algorithm>
#include <cmath>
// Helpers in this anonymous namespace are private to this source file.
namespace {
    // Theme colors use RGBA (red, green, blue, alpha); 255 alpha is opaque.
    const Color bg{25, 39, 30, 255}, cream{247, 232, 192, 255}, muted{166, 184, 158, 255}, green{159, 220, 112, 255}, wood{145, 96, 53, 255};
    // Five feather palettes, selected by the index of the friendly flock.
    const Color bodies[] = {{255, 241, 210, 255}, {188, 119, 62, 255}, {155, 180, 200, 255}, {75, 78, 80, 255}, {248, 196, 69, 255}};
    // A 16 by 16 sprite: dots are transparent, o is outline, w is feathers,
    // s is shadow, r is comb, b is beak/feet and k is eye.
    const char* pixels[] = {
        ".......rr.......",
        "......rrrr......",
        "......oowoo.....",
        ".....owwwwob....",
        ".....owwkwobb...",
        "..o..owwwwor....",
        ".owoowwwwwwo....",
        "owwwwwwwwwwwo...",
        "owwwsssswwwwo...",
        "owwsssssswwwo...",
        ".owwsssswwwwo...",
        "..owwwwwwwwo....",
        "...oooooooo.....",
        ".....b...b......",
        "....bb..bb......",
        "................"
    };
    // Draw the same sprite using the chosen breed palette. Each character
    // becomes a square of screen pixels; off centers it inside the cell.
    void hen(int x, int y, int size, int breed) {
        Color body = bodies[breed%5];
        Color shade = Color{(unsigned char)(body.r*0.78), (unsigned char)(body.g*0.78), (unsigned char)(body.b*0.78), 255};
        int p = std::max(1, size/16), off = (size-16*p)/2;
        for (int j = 0; j<16; j++) for (int i = 0; i<16; i++) {
            Color c;
            switch (pixels[j][i]) {
                case 'o':c = {54, 42, 31, 255};
                break;
                case 'w':c = body;
                break;
                case 's':c = shade;
                break;
                case 'r':c = {195, 52, 39, 255};
                break;
                case 'b':c = {238, 163, 58, 255};
                break;
                case 'k':c = BLACK;
                break;
                default:continue;
            }
            DrawRectangle(x+off+i*p, y+off+j*p, p, p, c);
        }
    }
    // Draw a net AFTER drawing a chicken so the net appears on top.
    void net(int x, int y, int s) {
        Color c{239, 208, 145, 255};
        int a = std::max(2, s/8);
        DrawRectangleLines(x+a, y+a, s-2*a, s-2*a, c);
        for (int i = 0; i<3; i++) {
            int d = (s-2*a)*i/2;
            DrawLine(x+a+d, y+a, x+s-a, y+s-a-d, c);
            DrawLine(x+a, y+a+d, x+s-a-d, y+s-a, c);
            DrawLine(x+a+d, y+s-a, x+s-a, y+a+d, c);
            DrawLine(x+a, y+s-a-d, x+s-a-d, y+a, c);
        }
    }
    // Raylib expects a C-style string, so convert with c_str().
    void text(const std::string& s, int x, int y, int size, Color c = cream) {
        DrawText(s.c_str(), x, y, size, c);
    }
}
// Constructor clamps the requested delay to a nonnegative value.
GraphicalView::GraphicalView(int delayMs):delay(std::max(0, delayMs)) {
}
// Destructor releases the Raylib window if it is still open.
GraphicalView::~GraphicalView() {
    if (open) CloseWindow();
}
// Store newest messages first and limit the history to 50 entries.
void GraphicalView::note(const std::string& s) {
    log.push_front(s);
    if (log.size()>50) log.pop_back();
}
// Engine callback: reset presentation state and open the window.
// The dimensions and fleet count come from the supplied match configuration.
void GraphicalView::onMatchStart(const MatchInfo& i) {
    opponent = i.opponent;
    status = "MATCH ACTIVE";
    attempts = hits = flocks = 0;
    total = (int) i.config.fleetLengths.size();
    finished = false;
    log.clear();
    heat.clear();
    // Initially our board is empty and the enemy board is unrevealed.
    int w = i.config.boardWidth, h = i.config.boardHeight;
    own = {w, h, std::vector<CellState>(w*h, CellState::Water)};
    enemy = {w, h, std::vector<CellState>(w*h, CellState::Unknown)};
    breeds.assign(w*h, -1);
    if (!open) {
        InitWindow(1200, 800, "Lowkeyevil - Battleship (Chicken Catcher)");
        open = IsWindowReady();
        if (open) SetTargetFPS(60);
    }
    note("Match started vs. "+opponent);
    render();
}
// Optional friendly-fleet metadata: record which breed belongs to each cell.
// This does not place ships in the engine or receive any enemy placements.
void GraphicalView::setOwnFleet(const std::vector<ShipPlacement>& fleet) {
    breeds.assign(own.width*own.height, -1);
    for (size_t n = 0; n<fleet.size(); n++) {
        const auto& p = fleet[n];
        for (int k = 0; k<p.length; k++) {
            // Horizontal placements advance x; vertical placements advance y.
            int x = p.origin.x+(p.horizontal ? k:0), y = p.origin.y+(p.horizontal ? 0:k);
            if (x >= 0 && x<own.width && y >= 0 && y<own.height) breeds[y*own.width+x] = (int) n;
        }
    }
    render();
}
// Engine callback: copy the latest snapshots; do not calculate game rules.
void GraphicalView::onBoards(const BoardSnapshot& a, const BoardSnapshot& b) {
    own = a;
    enemy = b;
    render();
}
// Engine callback: accept probability values only for matching dimensions.
// The UI displays these values; it never computes targeting probabilities.
void GraphicalView::onHeatmap(int w, int h, const std::vector<double>& v) {
    if (w == enemy.width && h == enemy.height && v.size() == (size_t) w*h) heat = v;
    render();
}
// Engine callback: display a status or error message in the event log.
void GraphicalView::onMessage(const std::string& s) {
    note(s);
    render();
}
// Engine callback: translate match events into display text and counters.
void GraphicalView::onEvent(const MatchEvent& e) {
    if (e.type == MatchEventType::YourTurn) {
        status = "OUR BOT'S TURN";
        render();
        return;
    }
    if (e.type == MatchEventType::GameOver) {
        finished = true;
        status = e.won ? "VICTORY!":"DEFEAT";
        note(status+" - "+e.reason);
        render();
        return;
    }
    // ShotResult describes our shot. A sunk result also counts as a hit.
    bool mine = e.type == MatchEventType::ShotResult;
    if (mine) {
        ++attempts;
        if (e.outcome != ShotOutcome::Miss)++hits;
        if (e.outcome == ShotOutcome::Sunk)++flocks;
    }
    // Convert zero-based (x,y) to human-readable coordinates, e.g. (0,0) = A1.
    std::string coord = std::string(1, char('A'+e.target.x))+std::to_string(e.target.y+1);
    note(std::string(mine ? "Our bot":"Opponent")+" at "+coord+" - "+(e.outcome == ShotOutcome::Miss ? "Miss":e.outcome == ShotOutcome::Hit ? "Chicken caught!":"Entire flock caught!"));
    status = mine ? "OPPONENT'S TURN":"OUR BOT'S TURN";
    render();
    if (mine) wait(delay);
}
// Keep drawing during the requested delay rather than sleeping the window.
void GraphicalView::wait(int ms) {
    double until = GetTime()+ms/1000.0;
    while (open && GetTime()<until) render();
}
// Optional final display loop, until the user closes the window.
void GraphicalView::holdOpen() {
    while (open) render();
}
// Draw one complete frame using the cached presentation state.
void GraphicalView::render() {
    if (!open) return;
    if (WindowShouldClose()) {
        CloseWindow();
        open = false;
        return;
    }
    if (IsKeyPressed(KEY_H)) showHeat = !showHeat;
    // Raylib drawing calls must be between BeginDrawing and EndDrawing.
    BeginDrawing();
    ClearBackground(bg);
    text("LOWKEYEVIL", 32, 24, 39);
    text("Battleship (Chicken Catcher)  /  vs. "+opponent, 34, 73, 20, muted);
    text(status, 890, 32, 21, green);
    // Local lambda draws either board. [&] lets it read the view members.
    auto board = [&](const BoardSnapshot& b, int left, bool mine) {
        text(mine ? "YOUR COOP":"ENEMY COOP", left, 122, 25);
        if (b.width <= 0 || b.height <= 0 || b.cells.size() != (size_t) b.width*b.height) return;
        // Fit any configured board inside a 410-pixel square.
        int s = std::min(410/b.width, 410/b.height), top = 190;
        DrawRectangleLinesEx(Rectangle{(float) left-5, (float) top-5, (float)(s*b.width+10), (float)(s*b.height+10)}, 3, wood);
        // Column labels use letters; row labels use one-based numbers.
        for (int x = 0; x<b.width; x++) {
            std::string l(1, char('A'+x));
            text(l, left+x*s+(s-MeasureText(l.c_str(), 15))/2, top-24, 15, muted);
        }
        for (int y = 0; y<b.height; y++) {
            text(std::to_string(y+1), left-29, top+y*s+(s-15)/2, 15, muted);
            for (int x = 0; x<b.width; x++) {
                // Row-major index = row * width + column. px/py are screen pixels.
                int idx = y*b.width+x, px = left+x*s, py = top+y*s;
                auto state = b.cells[idx];
                Color tile = (x+y)%2 ? Color{57, 87, 51, 255}:Color{64, 96, 56, 255};
                // Blend unknown enemy tiles toward gold using the supplied heat value.
                if (!mine && showHeat && state == CellState::Unknown && heat.size() == b.cells.size() && std::isfinite(heat[idx])) {
                    double t = std::clamp(heat[idx], 0.0, 1.0);
                    tile = Color{(unsigned char)(tile.r+(205-tile.r)*t), (unsigned char)(tile.g+(156-tile.g)*t), (unsigned char)(tile.b+(57-tile.b)*t), 255};
                }
                // Brown = partial catch; gold = entire flock caught.
                if (state == CellState::Hit) tile = {132, 81, 47, 255};
                if (state == CellState::Sunk) tile = {161, 124, 49, 255};
                DrawRectangle(px, py, s-2, s-2, tile);
                // Friendly chickens are visible; their breed comes from setOwnFleet.
                if (mine && (state == CellState::Ship || state == CellState::Hit || state == CellState::Sunk)) {
                    int breed = idx<(int) breeds.size() ? std::max(0, breeds[idx]):0;
                    hen(px, py, s-2, breed);
                }
                // Reveal enemy chickens only when the engine marks cells Sunk.
                // Enemy identities are unavailable, so use the white breed.
                if (!mine && state == CellState::Sunk) hen(px, py, s-2, 0);
                // Both partial and complete catches retain the net overlay.
                if (state == CellState::Hit || state == CellState::Sunk) net(px, py, s-2);
                // Draw a gray X on a missed tile.
                if (state == CellState::Miss) {
                    int a = s/3;
                    DrawLineEx(Vector2{(float)(px+a), (float)(py+a)}, Vector2{(float)(px+s-a), (float)(py+s-a)}, 2, muted);
                    DrawLineEx(Vector2{(float)(px+s-a), (float)(py+a)}, Vector2{(float)(px+a), (float)(py+s-a)}, 2, muted);
                }
            }
        }
    };
    // Reuse the same drawing code at two different screen positions.
    board(own, 65, true);
    board(enemy, 535, false);
    // Sidebar: own shot count, hit percentage, caught flocks and legend.
    text("TURN / ATTEMPTS", 978, 155, 16, muted);
    text(std::to_string(attempts), 978, 180, 38);
    text("ACCURACY", 978, 240, 16, muted);
    text(std::to_string(attempts ? 100*hits/attempts:0)+"%", 978, 265, 38);
    text("FLOCKS CAUGHT", 978, 325, 16, muted);
    text(std::to_string(flocks)+" / "+std::to_string(total), 978, 350, 35);
    hen(978, 420, 32, 0);
    text("Chicken", 1018, 427, 17);
    net(978, 458, 32);
    text("Caught", 1018, 465, 17);
    text("X   Miss", 978, 505, 18, muted);
    text("H: Heatmap", 978, 548, 18);
    text(showHeat ? "ON":"OFF", 978, 573, 16, green);
    // Show the four newest log entries, truncating long messages.
    DrawRectangle(28, 630, 1144, 145, Color{18, 29, 22, 255});
    text("LIVE EVENT LOG", 44, 641, 19, muted);
    for (int i = 0; i<std::min(4, (int) log.size()); i++) text(log[i].substr(0, 105), 44, 669+i*23, 18, i == 0 ? green:cream);
    // Overlay the result once the engine reports GameOver.
    if (finished) {
        DrawRectangle(430, 85, 340, 48, bg);
        text(status, 500, 94, 30, green);
    }
    EndDrawing();
}
