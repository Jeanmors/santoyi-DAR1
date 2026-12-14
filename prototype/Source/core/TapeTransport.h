// Santoyi DAR — tape transport state machine and tape position model.
//
// Position is measured in real units: inches of tape that have passed from the
// supply reel to the take-up reel (0 = head of the reel, tapeLengthIn = tail).
// No audio and no JUCE in here; the audio engine and UI drive it.
#pragma once

#include "core/ReelPhysics.h"

#include <cmath>

namespace santoyi
{

enum class TransportState { Stopped, Playing, Recording, Rewinding, FastForwarding };
enum class TapeSpeed { Ips15 = 15, Ips30 = 30 };

const char* toString (TransportState s) noexcept;

enum class CommandResult
{
    Ok,
    RejectedNoArmedTrack,     // RECORD needs at least one record-armed track
    RejectedWhileWinding,     // RECORD is not accepted during REW / FF
    RejectedSpeedWhileMoving, // speed change only with the transport stopped
    RejectedAtEndOfTape
};

const char* toString (CommandResult r) noexcept;

class TapeTransport
{
public:
    explicit TapeTransport (ReelSpec spec = reel14in5000ft());

    // ---- commands (the transport keys) ----
    CommandResult stop() noexcept;
    CommandResult play() noexcept;                       // also punches out of record
    CommandResult record (int armedTrackCount) noexcept; // REC+PLAY; punch-in from PLAY
    CommandResult rewind() noexcept;
    CommandResult fastForward() noexcept;
    CommandResult setSpeed (TapeSpeed) noexcept;

    // Call when the number of armed tracks changes: disarming the last track
    // while recording punches out to PLAY.
    void armedTrackCountChanged (int armedTrackCount) noexcept;

    // Load a different reel (only while stopped). Tape is rewound to the head.
    bool loadReel (const ReelSpec& spec) noexcept;

    // Advance the mechanical model by dt seconds.
    void advance (double dtSeconds) noexcept;

    // Snap the position to a multiple of `gridIn` (used by the audio engine so
    // that playback lands exactly on recorded cells).
    void quantizePosition (double gridIn) noexcept;

    // Jump to a tape position. The STOP key uses 0 so the track starts over.
    // PAUSE uses stop() and leaves the position where it is.
    void locate (double positionIn) noexcept;

    // ---- state ----
    TransportState state() const noexcept      { return state_; }
    TapeSpeed speed() const noexcept           { return speed_; }
    double speedIps() const noexcept           { return (double) static_cast<int> (speed_); }
    double positionIn() const noexcept         { return position_; }
    double velocityIps() const noexcept        { return velocity_; }   // signed
    double tapeLengthIn() const noexcept       { return spec_.tapeLengthIn(); }
    const ReelSpec& reel() const noexcept      { return spec_; }
    bool tapeMoving() const noexcept           { return std::abs (velocity_) > 0.0; }

    // Elapsed time at the selected play speed (what a tape-timer counter shows).
    double counterSeconds() const noexcept     { return position_ / speedIps(); }

    double supplyRadiusIn() const noexcept     { return packRadiusIn (spec_, spec_.tapeLengthIn() - position_); }
    double takeupRadiusIn() const noexcept     { return packRadiusIn (spec_, position_); }
    double supplyRpm() const noexcept          { return radPerSecToRpm (angularVelocity (velocity_, supplyRadiusIn())); }
    double takeupRpm() const noexcept          { return radPerSecToRpm (angularVelocity (velocity_, takeupRadiusIn())); }

    // Accumulated reel rotation (radians, positive = tape moving forward).
    double supplyAngle() const noexcept        { return supplyAngle_; }
    double takeupAngle() const noexcept        { return takeupAngle_; }

    // Wind (REW/FF) ballistics.
    static constexpr double kWindSpeedIps   = 300.0;
    static constexpr double kWindAccelIpss  = 200.0;

private:
    ReelSpec spec_;
    TransportState state_ = TransportState::Stopped;
    TapeSpeed speed_ = TapeSpeed::Ips30;
    double position_ = 0.0;
    double velocity_ = 0.0;
    double supplyAngle_ = 0.0;
    double takeupAngle_ = 0.0;
};

} // namespace santoyi
