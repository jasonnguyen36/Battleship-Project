# ui/ — agent zone

**AI coding agents are permitted here, and expected.** This is the one
directory in the repository where generated code is allowed.

Build the graphical view here. It implements the same `GameView` interface
(`provided/game_view.h`) that your terminal view implements, which is what
makes it droppable: your engine cannot tell which one is attached.

You are still responsible for this code. You will not be asked to justify
every line an agent wrote, but you will be asked how it is structured, how it
talks to the engine, and why the engine does not know it exists.

Worth having the agent build, if you want the demo to land: a live render of
whatever your targeting strategy is thinking. `GameView::onHeatmap()` exists
for exactly that.
