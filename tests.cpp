// ===========================================================================
//  CANDIDATE FILE - this is the only file you have to modify.
//  Build & run:  make run      (or: see README.md for the raw compiler line)
//
//  Requirements of DoorLockController (see ecu.hpp for the interfaces):
//
//   REQ-01  Once the vehicle speed has been >= 20 km/h for at least 500 ms,
//           the controller sends CAN frame 0x1A0, DLC 1, data[0] = 0x01 and
//           reports isLocked() == true.
//           (The first sample >= 20 km/h only starts the timer; the lock is
//            sent on a later sample.)
//   REQ-02  A sample below 20 km/h resets the debounce timer.
//   REQ-03  While locked, no further lock frames are sent.
//   REQ-04  onUnlockRequest() sends 0x1A0, DLC 1, data[0] = 0x00 and reports
//           isLocked() == false. Re-locking requires a full debounce again.
//   REQ-05  If ICanBus::send() fails while locking, DTC 0x0C01 is logged and
//           the controller stays unlocked.
//   REQ-06  If ICanBus::send() fails while unlocking, DTC 0x0C02 is logged and
//           the controller stays locked.
// ===========================================================================

#include "ecu.hpp"
#include "mini_test.hpp"

#include <vector>

// --- Test doubles ----------------------------------------------------------

// STUB: feeds a value the unit under test asks for. Given to you.
class FakeClock : public IClock {
public:
    FakeClock() : ms(0) {}
    std::uint32_t nowMs() const { return ms; }
    void advance(std::uint32_t d) { ms += d; }
    std::uint32_t ms;
};

// MOCK: records the interactions so the test can assert on them. Given to you.
class MockCanBus : public ICanBus {
public:
    struct Frame {
        std::uint32_t id;
        std::uint8_t  data[8];
        std::uint8_t  len;
    };

    MockCanBus() : sendResult(true) {}

    bool send(std::uint32_t id, const std::uint8_t* data, std::uint8_t len) {
        Frame f;
        f.id = id;
        f.len = len;
        for (std::uint8_t i = 0; i < len && i < 8; ++i) f.data[i] = data[i];
        frames.push_back(f);
        return sendResult;
    }

    std::vector<Frame> frames;   // every frame the unit under test transmitted
    bool sendResult;             // make send() fail by setting this to false
};

// TASK 5: turn this into a mock that records the logged DTC codes.
class MockDiagLog : public IDiagLog {
public:
    void logDtc(std::uint16_t code) {
        (void)code; // TODO
    }
    // TODO: add the member(s) you need to assert on.
};

// --- Worked example (already solved, use it as the pattern) ----------------

TEST(Example_UnlockSendsZeroPayload) {
    MockCanBus  bus;
    FakeClock   clock;
    MockDiagLog log;
    DoorLockController sut(bus, clock, log);

    sut.onUnlockRequest();

    REQUIRE(bus.frames.size() == 1u);
    CHECK_EQ(bus.frames[0].id, DoorLockController::kLockFrameId);
    CHECK_EQ(bus.frames[0].len, 1);
    CHECK_EQ(bus.frames[0].data[0], 0x00);
    CHECK_EQ(sut.isLocked(), false);
}

// --- Your tasks ------------------------------------------------------------

// TASK 1 (REQ-01): speed stays >= 20 km/h for 500 ms -> lock frame 0x1A0 / 0x01
//                  is sent exactly once and isLocked() becomes true.
TEST(Task1_LocksAfterDebounceAboveThreshold) {
    // TODO
}

// TASK 2 (REQ-01/02): no lock before the 500 ms elapsed, and a sample below
//                     20 km/h restarts the debounce.
TEST(Task2_DoesNotLockTooEarlyAndSpeedDropResetsTimer) {
    // TODO
}

// TASK 3 (REQ-03): while locked, additional speed samples send nothing.
TEST(Task3_NoRepeatedLockFrames) {
    // TODO
}

// TASK 4 (REQ-04): after an unlock, the controller must debounce again before
//                  it re-locks.
TEST(Task4_RelockRequiresFullDebounce) {
    // TODO
}

// TASK 5 (REQ-05): bus send failure while locking -> DTC 0x0C01 logged and the
//                  controller stays unlocked. (Finish MockDiagLog first.)
TEST(Task5_LogsDtcWhenLockFrameCannotBeSent) {
    // TODO
}

// TASK 6 (REQ-06): write this test yourself - name it, specify it, assert it.
//                  Hint: what happens to the state when the unlock frame fails?

MINITEST_MAIN
