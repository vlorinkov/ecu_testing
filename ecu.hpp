// Code under test: a speed-dependent auto door lock function of a Body Control ECU.
#ifndef ECU_HPP
#define ECU_HPP

#include <cstdint>

// --- Dependencies (to be mocked / stubbed in the tests) ---------------------

// Transmits a CAN frame. Returns false when the TX queue is full / bus off.
class ICanBus {
public:
    virtual ~ICanBus() {}
    virtual bool send(std::uint32_t id, const std::uint8_t* data, std::uint8_t len) = 0;
};

// Free running millisecond tick (e.g. OS tick counter).
class IClock {
public:
    virtual ~IClock() {}
    virtual std::uint32_t nowMs() const = 0;
};

// Diagnostic event memory.
class IDiagLog {
public:
    virtual ~IDiagLog() {}
    virtual void logDtc(std::uint16_t code) = 0;
};

// --- Unit under test -------------------------------------------------------

class DoorLockController {
public:
    static const std::uint32_t kLockFrameId   = 0x1A0;
    static const std::uint16_t kLockSpeedKmh  = 20;
    static const std::uint32_t kDebounceMs    = 500;
    static const std::uint16_t kDtcLockFailed   = 0x0C01;
    static const std::uint16_t kDtcUnlockFailed = 0x0C02;

    DoorLockController(ICanBus& bus, IClock& clock, IDiagLog& log);

    // Called cyclically by the task scheduler with the current vehicle speed.
    void onSpeedSample(std::uint16_t speedKmh);

    // Called when the driver pulls the inner door handle.
    void onUnlockRequest();

    bool isLocked() const;

private:
    ICanBus&  bus_;
    IClock&   clock_;
    IDiagLog& log_;
    bool          locked_;
    bool          armed_;
    std::uint32_t aboveSinceMs_;
};

#endif // ECU_HPP
