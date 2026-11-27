#include "ecu.hpp"

// Out-of-line definitions, so the constants can also be odr-used (bound to a reference).
const std::uint32_t DoorLockController::kLockFrameId;
const std::uint16_t DoorLockController::kLockSpeedKmh;
const std::uint32_t DoorLockController::kDebounceMs;
const std::uint16_t DoorLockController::kDtcLockFailed;
const std::uint16_t DoorLockController::kDtcUnlockFailed;

DoorLockController::DoorLockController(ICanBus& bus, IClock& clock, IDiagLog& log)
    : bus_(bus), clock_(clock), log_(log), locked_(false), armed_(false), aboveSinceMs_(0) {}

void DoorLockController::onSpeedSample(std::uint16_t speedKmh) {
    if (speedKmh < kLockSpeedKmh) {   // REQ-02: below threshold -> disarm
        armed_ = false;
        return;
    }
    if (!armed_) {                    // first sample above threshold starts the timer
        armed_ = true;
        aboveSinceMs_ = clock_.nowMs();
        return;
    }
    if (locked_) {                    // REQ-03: lock command is sent only once
        return;
    }
    if (clock_.nowMs() - aboveSinceMs_ < kDebounceMs) {
        return;
    }
    const std::uint8_t payload = 0x01;            // REQ-01
    if (bus_.send(kLockFrameId, &payload, 1)) {
        locked_ = true;
    } else {
        log_.logDtc(kDtcLockFailed);              // REQ-05: stay unlocked, retry next sample
    }
}

void DoorLockController::onUnlockRequest() {
    const std::uint8_t payload = 0x00;            // REQ-04
    if (bus_.send(kLockFrameId, &payload, 1)) {
        locked_ = false;
        armed_  = false;                          // re-locking requires a full debounce again
    } else {
        log_.logDtc(kDtcUnlockFailed);
    }
}

bool DoorLockController::isLocked() const {
    return locked_;
}
