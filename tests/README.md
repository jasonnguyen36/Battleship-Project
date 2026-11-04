# tests/ — by-hand zone

**No AI coding agents.** Tests are code; the same rule applies here as in
`engine/`. Do not ask an agent to write tests.

Every pull request adds tests for the by-hand code it adds. CI runs them on
every push.

```
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Start from `example_test.cpp`. Add each new test file to the `unit_tests` list
in `CMakeLists.txt`.

You can test all of this without a server or a disk: inject `InMemoryStore`
instead of a file, `PracticeMatch` instead of the network, and compare your
terminal view's output against a checked-in expected string.

Which fake goes where: a fake `Match` (`PracticeMatch`, or one you write) tests
your engine; the local jar tests the whole client end to end. The one thing a
fake `Match` cannot test is `RemoteMatch` itself — it replaces it.  For that,
implement `LineConnection` with scripted lines and feed your `RemoteMatch`
exactly what a server would say, including what a correct server never says: a
malformed line.  Optional, but your error handling deserves tests too.
