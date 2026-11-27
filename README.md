# C++ unit-testing interview - Body Control ECU auto door lock

~60 min, hands-on. Candidate writes tests with hand-written test doubles.
No external test framework (`mini_test.hpp` is a 70-line harness).

## Build

```
make run                 # builds + runs the candidate tests
make run-solution        # interviewer key
```

Without `make`:

```
g++ -std=c++11 -Wall -Wextra -g tests.cpp ecu.cpp -o tests && ./tests
```

## Files

| File | Who touches it |
|---|---|
| `ecu.hpp` / `ecu.cpp` | code under test - read only |
| `mini_test.hpp` | harness - read only (`TEST`, `CHECK`, `CHECK_EQ`, `REQUIRE`) |
| `tests.cpp` | **candidate works here** - 6 tasks |
| `tests_solution.cpp` | interviewer key - do not share |

## Flow

1. 5 min - candidate reads `ecu.hpp` + the REQ list at the top of `tests.cpp`,
   then explains out loud what has to be mocked and why.
2. 40 min - Tasks 1-6. Tasks 1-3 are the baseline, 4-6 separate the levels.
   Pseudo code on a whiteboard is acceptable if the compiler gets in the way;
   compiling is a bonus, not the goal.
3. 10 min - discussion, see below.

## What to look for

- Distinguishes a **stub** (`FakeClock`, feeds values in) from a **mock**
  (`MockCanBus`, records interactions for assertions). Asking "why is time
  injected instead of calling the OS tick?" is a good sign.
- Asserts the **frame content** (ID `0x1A0`, DLC 1, payload), not just
  "something was sent".
- Asserts **negatives**: nothing sent before the debounce, nothing sent twice.
- Boundary values: 499 ms vs 500 ms, 19 vs 20 km/h.
- One behaviour per test, name says the requirement, arrange/act/assert.
- Task 6: can they derive a test case from a requirement without being handed
  the assertions?

## Discussion questions (no coding)

- The debounce is driven by an injected clock. How would you test this
  component if `DoorLockController` called `GetTickCount()` directly?
- Where does this unit test stop and a SIL/HIL test case on CANoe start?
  Which of REQ-01..06 would you still verify on the bench, and why?
- Requirement coverage vs code coverage - which one do these 6 tests give you?
- The CAN frame ID is hard-coded in the controller. Problem or not?
- How would these tests be traced to requirements in a V-Model / ASPICE
  project, and how would they run in CI?

## Known seeded discussion point

`onSpeedSample()` only starts the debounce timer on the *first* sample at or
above the threshold, so locking always needs at least two cyclic calls. That is
deliberate - a strong candidate notices it, writes a test that pins the current
behaviour, and asks whether the requirement or the code is wrong.
