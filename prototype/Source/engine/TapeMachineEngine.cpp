#include "engine/TapeMachineEngine.h"

#include <cmath>

namespace santoyi
{

namespace
{
    int64_t cellsFor (const ReelSpec& s) { return (int64_t) std::ceil (s.tapeLengthIn() * TapeMachineEngine::kCellsPerInch) + 2; }

    // Positions are accumulated in doubles; snap values within a hair of the
    // grid so a 1:1 or 2:1 speed lands exactly on cells.
    double snapCell (double c) noexcept
    {
        const double r = std::round (c);
        return std::abs (c - r) < 1e-3 ? r : c;
    }
}

TapeMachineEngine::TapeMachineEngine()
    : tape_ (std::make_unique<TapeStore> (kNumTracks, cellsFor (transport_.reel())))
{
    for (auto& a : armed_) a.store (false);
    for (auto& p : peaks_) p.store (0.0f);
    service();
}

TapeMachineEngine::~TapeMachineEngine() = default;

int TapeMachineEngine::armedCount() const noexcept
{
    int n = 0;
    for (auto& a : armed_) n += a.load() ? 1 : 0;
    return n;
}

void TapeMachineEngine::enteringRoll()
{
    // Snap to the tape distance covered in one sample period at this speed,
    // measured from the head of the reel. Every pass started from STOP at the
    // same speed then lands on the same lattice of cells, so playback of a
    // take reads back exactly the samples that were recorded.
    transport_.quantizePosition (transport_.speedIps() / sampleRate_);
}

CommandResult TapeMachineEngine::play()
{
    const juce::SpinLock::ScopedLockType sl (lock_);
    const bool wasRolling = transport_.state() == TransportState::Playing || transport_.state() == TransportState::Recording;
    if (! wasRolling) enteringRoll();
    return transport_.play();
}

CommandResult TapeMachineEngine::record()
{
    const int n = armedCount();
    const juce::SpinLock::ScopedLockType sl (lock_);
    const bool wasRolling = transport_.state() == TransportState::Playing;
    if (! wasRolling && transport_.state() == TransportState::Stopped) enteringRoll();
    if (! wasRolling) lastInput_.fill (0.0f);
    return transport_.record (n);
}

CommandResult TapeMachineEngine::stop()        { const juce::SpinLock::ScopedLockType sl (lock_); return transport_.stop(); }
CommandResult TapeMachineEngine::rewind()      { const juce::SpinLock::ScopedLockType sl (lock_); return transport_.rewind(); }
CommandResult TapeMachineEngine::fastForward() { const juce::SpinLock::ScopedLockType sl (lock_); return transport_.fastForward(); }
CommandResult TapeMachineEngine::setSpeed (TapeSpeed s) { const juce::SpinLock::ScopedLockType sl (lock_); return transport_.setSpeed (s); }

bool TapeMachineEngine::loadReel (const ReelSpec& spec)
{
    auto fresh = std::make_unique<TapeStore> (kNumTracks, cellsFor (spec));
    fresh->refillPool (256);
    std::unique_ptr<TapeStore> old;
    {
        const juce::SpinLock::ScopedLockType sl (lock_);
        if (! transport_.loadReel (spec))
            return false;
        old = std::move (tape_);
        tape_ = std::move (fresh);
    }
    return true; // old reel freed here, off the audio thread
}

void TapeMachineEngine::setArmed (int track, bool armed)
{
    armed_[(size_t) track].store (armed);
    const int n = armedCount();
    const juce::SpinLock::ScopedLockType sl (lock_);
    transport_.armedTrackCountChanged (n);
}

TapeTransport TapeMachineEngine::transportSnapshot() const
{
    const juce::SpinLock::ScopedLockType sl (lock_);
    return transport_;
}

void TapeMachineEngine::advanceWithoutAudio (double seconds)
{
    const juce::SpinLock::ScopedLockType sl (lock_);
    transport_.advance (seconds);
}

void TapeMachineEngine::service()
{
    // ~16 MB of spare tape, enough for > 1 s of 16-track recording at 30 ips.
    TapeStore* t = nullptr;
    {
        const juce::SpinLock::ScopedLockType sl (lock_);
        t = tape_.get();
    }
    if (t != nullptr) t->refillPool (64);
}

void TapeMachineEngine::prepare (double sampleRate)
{
    const juce::SpinLock::ScopedLockType sl (lock_);
    sampleRate_ = sampleRate > 0.0 ? sampleRate : 48000.0;
    lastInput_.fill (0.0f);
}

void TapeMachineEngine::processBlock (const float* const* in, int numIn, float* const* out, int numOut, int numSamples) noexcept
{
    for (int c = 0; c < numOut; ++c)
        if (out[c] != nullptr)
            juce::FloatVectorOperations::clear (out[c], numSamples);

    const juce::SpinLock::ScopedLockType sl (lock_);

    const TransportState st = transport_.state();
    const bool rolling = st == TransportState::Playing || st == TransportState::Recording;
    const double startIn = transport_.positionIn();
    const double lengthIn = transport_.tapeLengthIn();
    const double ips = transport_.velocityIps();
    transport_.advance (numSamples / sampleRate_);

    const double step = ips * kCellsPerInch / sampleRate_; // tape cells per sample
    const double startCell = snapCell (startIn * kCellsPerInch);
    const int64_t endCell = (int64_t) (lengthIn * kCellsPerInch);

    for (int t = 0; t < kNumTracks; ++t)
    {
        const bool armed = armed_[(size_t) t].load (std::memory_order_relaxed);
        const float* src = numIn > 0 ? in[t % numIn] : nullptr;
        float* dst = numOut > 0 ? out[t % numOut] : nullptr;
        float peak = 0.0f;

        const bool recordingThis = st == TransportState::Recording && armed;
        // Input monitoring: an armed track listens to its input when stopped
        // or recording (the way a multitrack switches armed tracks to input).
        const bool monitorInput = armed && (st == TransportState::Stopped || recordingThis);

        if (recordingThis && src != nullptr)
        {
            float x0 = lastInput_[(size_t) t];
            for (int i = 0; i < numSamples; ++i)
            {
                const double c0 = startCell + step * i;
                if (c0 >= (double) endCell) break;
                const float x1 = src[i];
                tape_->writeSpan (t, c0, x0, c0 + step, x1);
                x0 = x1;
            }
            lastInput_[(size_t) t] = x0;
        }

        for (int i = 0; i < numSamples; ++i)
        {
            float s = 0.0f;
            if (monitorInput)
                s = src != nullptr ? src[i] : 0.0f;
            else if (rolling)
            {
                const double c = startCell + step * (i + 1);
                s = c < (double) endCell ? tape_->readAt (t, c) : 0.0f;
            }
            if (dst != nullptr) dst[i] += s;
            peak = std::max (peak, std::abs (s));
        }

        float prev = peaks_[(size_t) t].load (std::memory_order_relaxed);
        while (peak > prev && ! peaks_[(size_t) t].compare_exchange_weak (prev, peak)) {}
    }
}

void TapeMachineEngine::audioDeviceIOCallbackWithContext (const float* const* inputChannelData, int numInputChannels,
                                                          float* const* outputChannelData, int numOutputChannels,
                                                          int numSamples, const juce::AudioIODeviceCallbackContext&)
{
    processBlock (inputChannelData, numInputChannels, outputChannelData, numOutputChannels, numSamples);
}

void TapeMachineEngine::audioDeviceAboutToStart (juce::AudioIODevice* device)
{
    prepare (device != nullptr ? device->getCurrentSampleRate() : 48000.0);
    deviceRunning_.store (true);
}

void TapeMachineEngine::audioDeviceStopped()
{
    deviceRunning_.store (false);
}

} // namespace santoyi
