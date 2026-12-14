#include "core/TapeTransport.h"

#include <algorithm>
#include <cmath>

namespace santoyi
{

const char* toString (TransportState s) noexcept
{
    switch (s)
    {
        case TransportState::Stopped:        return "STOP";
        case TransportState::Playing:        return "PLAY";
        case TransportState::Recording:      return "RECORD";
        case TransportState::Rewinding:      return "REWIND";
        case TransportState::FastForwarding: return "FAST FWD";
    }
    return "?";
}

const char* toString (CommandResult r) noexcept
{
    switch (r)
    {
        case CommandResult::Ok:                       return "ok";
        case CommandResult::RejectedNoArmedTrack:     return "rejected: no track record-armed";
        case CommandResult::RejectedWhileWinding:     return "rejected: transport is winding";
        case CommandResult::RejectedSpeedWhileMoving: return "rejected: stop the tape to change speed";
        case CommandResult::RejectedAtEndOfTape:      return "rejected: end of tape";
    }
    return "?";
}

TapeTransport::TapeTransport (ReelSpec spec) : spec_ (spec) {}

CommandResult TapeTransport::stop() noexcept
{
    state_ = TransportState::Stopped;
    velocity_ = 0.0; // brakes
    return CommandResult::Ok;
}

CommandResult TapeTransport::play() noexcept
{
    if (position_ >= tapeLengthIn())
        return CommandResult::RejectedAtEndOfTape;

    state_ = TransportState::Playing;
    velocity_ = speedIps(); // capstan servo locked to speed
    return CommandResult::Ok;
}

CommandResult TapeTransport::record (int armedTrackCount) noexcept
{
    if (state_ == TransportState::Rewinding || state_ == TransportState::FastForwarding)
        return CommandResult::RejectedWhileWinding;
    if (armedTrackCount <= 0)
        return CommandResult::RejectedNoArmedTrack;
    if (position_ >= tapeLengthIn())
        return CommandResult::RejectedAtEndOfTape;

    state_ = TransportState::Recording;
    velocity_ = speedIps();
    return CommandResult::Ok;
}

CommandResult TapeTransport::rewind() noexcept
{
    state_ = TransportState::Rewinding;
    if (velocity_ > 0.0) velocity_ = 0.0;
    return CommandResult::Ok;
}

CommandResult TapeTransport::fastForward() noexcept
{
    state_ = TransportState::FastForwarding;
    if (velocity_ < 0.0) velocity_ = 0.0;
    return CommandResult::Ok;
}

CommandResult TapeTransport::setSpeed (TapeSpeed s) noexcept
{
    if (state_ != TransportState::Stopped)
        return CommandResult::RejectedSpeedWhileMoving;
    speed_ = s;
    return CommandResult::Ok;
}

void TapeTransport::armedTrackCountChanged (int armedTrackCount) noexcept
{
    if (state_ == TransportState::Recording && armedTrackCount <= 0)
        state_ = TransportState::Playing; // punch out, tape keeps rolling
}

bool TapeTransport::loadReel (const ReelSpec& spec) noexcept
{
    if (state_ != TransportState::Stopped)
        return false;
    spec_ = spec;
    position_ = 0.0;
    supplyAngle_ = takeupAngle_ = 0.0;
    return true;
}

void TapeTransport::quantizePosition (double gridIn) noexcept
{
    if (gridIn > 0.0)
        position_ = std::round (position_ / gridIn) * gridIn;
}

void TapeTransport::locate (double positionIn) noexcept
{
    position_ = std::clamp (positionIn, 0.0, tapeLengthIn());
}

void TapeTransport::advance (double dt) noexcept
{
    if (dt <= 0.0)
        return;

    // Wind ballistics: ramp toward +/- wind speed.
    if (state_ == TransportState::Rewinding || state_ == TransportState::FastForwarding)
    {
        const double target = state_ == TransportState::FastForwarding ? kWindSpeedIps : -kWindSpeedIps;
        const double step = kWindAccelIpss * dt;
        if (velocity_ < target) velocity_ = std::min (target, velocity_ + step);
        else                    velocity_ = std::max (target, velocity_ - step);
    }

    if (! tapeMoving())
        return;

    // Integrate reel angles over the step. Because R depends on position, use
    // a few sub-steps so large dt (UI timer) stays accurate.
    const int sub = std::max (1, (int) std::ceil (std::abs (velocity_) * dt / 1.0)); // <= 1 in per sub-step
    const double h = dt / sub;
    for (int i = 0; i < sub; ++i)
    {
        const double mid = std::clamp (position_ + 0.5 * velocity_ * h, 0.0, tapeLengthIn());
        supplyAngle_ += angularVelocity (velocity_, packRadiusIn (spec_, tapeLengthIn() - mid)) * h;
        takeupAngle_ += angularVelocity (velocity_, packRadiusIn (spec_, mid)) * h;
        position_ += velocity_ * h;

        if (position_ >= tapeLengthIn())
        {
            position_ = tapeLengthIn();
            stop(); // tape ran out at the tail
            return;
        }
        if (position_ <= 0.0)
        {
            position_ = 0.0;
            stop(); // fully rewound
            return;
        }
    }
}

} // namespace santoyi
