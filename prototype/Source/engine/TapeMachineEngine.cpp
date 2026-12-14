#include "engine/TapeMachineEngine.h"

#include <algorithm>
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
    for (auto& c : inputChannel_) c.store (-1);
    for (auto& m : monitorMode_) m.store (-1);
    for (auto& o : outputBus_) o.store (-2);
    for (auto& g : gain_) g.store (1.0f);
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
CommandResult TapeMachineEngine::pause()       { const juce::SpinLock::ScopedLockType sl (lock_); return transport_.stop(); }

CommandResult TapeMachineEngine::returnToStart()
{
    const juce::SpinLock::ScopedLockType sl (lock_);
    const auto r = transport_.stop();
    transport_.locate (0.0);
    return r;
}

bool TapeMachineEngine::locate (double positionIn)
{
    const juce::SpinLock::ScopedLockType sl (lock_);
    const TransportState st = transport_.state();
    if (st == TransportState::Recording
        || st == TransportState::Rewinding
        || st == TransportState::FastForwarding)
        return false;
    transport_.locate (positionIn);
    return true;
}

void TapeMachineEngine::readPeaks (int track, double startIn, double endIn, float* mins, float* maxs, int count) const
{
    if (mins == nullptr || maxs == nullptr || count <= 0)
        return;

    const juce::SpinLock::ScopedLockType sl (lock_);
    for (int i = 0; i < count; ++i)
        mins[i] = maxs[i] = 0.0f;

    if (tape_ == nullptr || track < 0 || track >= kNumTracks || ! (endIn > startIn))
        return;

    const double a = startIn * kCellsPerInch;
    const double b = endIn * kCellsPerInch;
    const int64_t total = tape_->totalCells();

    for (int i = 0; i < count; ++i)
    {
        const double c0 = a + (b - a) * ((double) i / (double) count);
        const double c1 = a + (b - a) * ((double) (i + 1) / (double) count);
        int64_t i0 = (int64_t) std::floor (c0);
        int64_t i1 = (int64_t) std::ceil (c1);
        if (i1 <= i0)
            ++i1;

        const int64_t hop = std::max<int64_t> (1, (i1 - i0) / 8);
        float mn = 0.0f, mx = 0.0f;
        bool any = false;
        auto take = [&] (int64_t c)
        {
            if (c < 0 || c >= total)
                return;
            const float s = tape_->readCell (track, c);
            if (! any) { mn = mx = s; any = true; }
            else { mn = std::min (mn, s); mx = std::max (mx, s); }
        };
        for (int64_t c = i0; c < i1; c += hop)
            take (c);
        take (i1 - 1);
        if (any)
        {
            mins[i] = mn;
            maxs[i] = mx;
        }
    }
}

void TapeMachineEngine::copyTape (int track, double startIn, double endIn, std::vector<float>& dst) const
{
    const juce::SpinLock::ScopedLockType sl (lock_);
    dst.clear();
    if (tape_ == nullptr || track < 0 || track >= kNumTracks || ! (endIn > startIn))
        return;

    const int64_t a = (int64_t) std::floor (startIn * kCellsPerInch);
    int64_t n = (int64_t) std::floor (endIn * kCellsPerInch) - a;
    if (n <= 0)
        return;
    if (n > 2000000)
        n = 2000000;

    dst.resize ((size_t) n);
    const int64_t total = tape_->totalCells();
    for (int64_t i = 0; i < n; ++i)
    {
        const int64_t c = a + i;
        dst[(size_t) i] = (c >= 0 && c < total) ? tape_->readCell (track, c) : 0.0f;
    }
}

void TapeMachineEngine::writeTape (int track, double startIn, const std::vector<float>& src)
{
    const juce::SpinLock::ScopedLockType sl (lock_);
    if (tape_ == nullptr || track < 0 || track >= kNumTracks || src.empty())
        return;

    const int64_t start = (int64_t) std::floor (startIn * kCellsPerInch);
    const int64_t total = tape_->totalCells();
    for (size_t i = 0; i < src.size(); ++i)
    {
        const int64_t c = start + (int64_t) i;
        if (c < 0)
            continue;
        if (c >= total)
            break;
        const float s = src[i];
        if (s == 0.0f && tape_->readCell (track, c) == 0.0f)
            continue;
        tape_->writeCell (track, c, s);
    }
}

void TapeMachineEngine::eraseTape (int track, double startIn, double endIn)
{
    const juce::SpinLock::ScopedLockType sl (lock_);
    if (tape_ == nullptr || track < 0 || track >= kNumTracks || ! (endIn > startIn))
        return;

    const int64_t a = (int64_t) std::floor (startIn * kCellsPerInch);
    const int64_t b = (int64_t) std::floor (endIn * kCellsPerInch);
    const int64_t total = tape_->totalCells();
    for (int64_t c = a; c < b; ++c)
    {
        if (c < 0 || c >= total)
            continue;
        if (tape_->readCell (track, c) != 0.0f)
            tape_->writeCell (track, c, 0.0f);
    }
}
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

void TapeMachineEngine::setInputChannel (int track, int channel) noexcept
{
    if (track < 0 || track >= kNumTracks) return;
    inputChannel_[(size_t) track].store (channel < 0 ? -1 : channel);
}

int TapeMachineEngine::inputChannel (int track) const noexcept
{
    if (track < 0 || track >= kNumTracks) return -1;
    return inputChannel_[(size_t) track].load();
}

void TapeMachineEngine::setMonitorMode (int track, int mode) noexcept
{
    if (track < 0 || track >= kNumTracks) return;
    monitorMode_[(size_t) track].store (mode < 0 ? -1 : mode);
}

int TapeMachineEngine::monitorMode (int track) const noexcept
{
    if (track < 0 || track >= kNumTracks) return -1;
    return monitorMode_[(size_t) track].load();
}

void TapeMachineEngine::setOutputBus (int track, int bus) noexcept
{
    if (track < 0 || track >= kNumTracks) return;
    outputBus_[(size_t) track].store (bus < -3 ? -2 : bus);
}

int TapeMachineEngine::outputBus (int track) const noexcept
{
    if (track < 0 || track >= kNumTracks) return -2;
    return outputBus_[(size_t) track].load();
}

void TapeMachineEngine::setGain (int track, float gain) noexcept
{
    if (track < 0 || track >= kNumTracks) return;
    gain_[(size_t) track].store (juce::jlimit (0.0f, 1.0f, gain));
}

float TapeMachineEngine::gain (int track) const noexcept
{
    if (track < 0 || track >= kNumTracks) return 1.0f;
    return gain_[(size_t) track].load();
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
    for (auto& v : voice_)
        v.prepare (sampleRate_);
    pathSampleRate_ = 0.0;
    pathIps_ = -1.0;
    resumeValid_ = false;
}

void TapeMachineEngine::processBlock (const float* const* in, int numIn, float* const* out, int numOut, int numSamples) noexcept
{
    juce::ScopedNoDenormals noDenormals;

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

    // EQ and gap follow the selected play speed, not the wind speed.
    const double playIps = transport_.speedIps();
    const bool rateChanged = pathSampleRate_ < sampleRate_ || pathSampleRate_ > sampleRate_;
    const bool speedChanged = pathIps_ < playIps || pathIps_ > playIps;
    if (rateChanged || speedChanged)
    {
        for (auto& v : voice_)
            v.update (sampleRate_, playIps);
        pathSampleRate_ = sampleRate_;
        pathIps_ = playIps;
    }

    // A locate jumps the head. Drop filter memory so it does not ring across the jump.
    if (rolling && resumeValid_
        && std::abs (startCell - resumeCell_) > std::max (2.0, std::abs (step) * 2.0))
    {
        for (auto& v : voice_)
            v.reset();
    }
    if (rolling)
    {
        resumeCell_ = startCell + step * (double) numSamples;
        resumeValid_ = true;
    }

    // The master curve needs the whole sum first. A block bigger than the
    // scratch stays a straight add. Typical device blocks fit.
    const bool colorMaster = numSamples > 0 && numSamples <= (int) master_.size();
    if (colorMaster)
        juce::FloatVectorOperations::clear (master_.data(), numSamples);

    for (int t = 0; t < kNumTracks; ++t)
    {
        const bool armed = armed_[(size_t) t].load (std::memory_order_relaxed);
        const int inSel = inputChannel_[(size_t) t].load (std::memory_order_relaxed);
        const int mon = monitorMode_[(size_t) t].load (std::memory_order_relaxed);
        const int bus = outputBus_[(size_t) t].load (std::memory_order_relaxed);
        const float gain = gain_[(size_t) t].load (std::memory_order_relaxed);

        const float* src = nullptr;
        if (numIn > 0)
        {
            const int srcIndex = inSel < 0 ? (t % numIn) : inSel;
            if (srcIndex >= 0 && srcIndex < numIn && in[srcIndex] != nullptr)
                src = in[srcIndex];
        }
        float peak = 0.0f;

        const bool recordingThis = st == TransportState::Recording && armed;
        // -1 and auto: an armed track hears its input while stopped or recording.
        // off: the tape. in: the input, armed or not.
        const bool autoMonitor = armed && (st == TransportState::Stopped || recordingThis);
        const bool monitorInput = mon == 0 ? false : mon == 2 ? true : autoMonitor;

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

        auto& voice = voice_[(size_t) t];
        for (int i = 0; i < numSamples; ++i)
        {
            float s = 0.0f;
            if (monitorInput)
                s = voice.monitor (src != nullptr ? src[i] : 0.0f);
            else if (rolling)
            {
                const double c = startCell + step * (i + 1);
                s = c < (double) endCell ? voice.playback (tape_->readAt (t, c)) : 0.0f;
            }
            else if (i == 0)
            {
                // Stopped and not monitoring: cut, and drop the filter memory.
                voice.reset();
            }
            peak = std::max (peak, std::abs (s));
            s *= gain;
            if (bus == -3)
            {
                // This lane was taken off the sequence. It does not feed an output.
            }
            else if (bus < -1)
            {
                if (numOut > 0 && out[t % numOut] != nullptr)
                    out[t % numOut][i] += s;
            }
            else if (bus == -1)
            {
                if (colorMaster)
                    master_[(size_t) i] += s;
                else
                {
                    if (numOut > 0 && out[0] != nullptr) out[0][i] += s;
                    if (numOut > 1 && out[1] != nullptr) out[1][i] += s;
                }
            }
            else if (bus < numOut && out[bus] != nullptr)
            {
                out[bus][i] += s;
            }
        }

        float prev = peaks_[(size_t) t].load (std::memory_order_relaxed);
        while (peak > prev && ! peaks_[(size_t) t].compare_exchange_weak (prev, peak)) {}
    }

    if (colorMaster)
    {
        for (int i = 0; i < numSamples; ++i)
        {
            const float y = tape_detail::sumCurve (master_[(size_t) i]);
            if (numOut > 0 && out[0] != nullptr) out[0][i] += y;
            if (numOut > 1 && out[1] != nullptr) out[1][i] += y;
        }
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
