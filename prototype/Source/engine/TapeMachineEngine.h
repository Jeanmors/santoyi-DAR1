// Santoyi DAR — the 16-track tape machine audio engine.
//
// Sits between juce::AudioDeviceManager and the core model. Each audio block:
//   1. advance the transport by exactly numSamples / sampleRate seconds,
//   2. RECORD: armed tracks take their input channel and are written onto the
//      tape at the head position (overwrite; no undo),
//   3. PLAY/RECORD: un-armed tracks are read back off the tape,
//   4. each track goes out on a line output (track n -> output n mod outs),
//      like a multitrack's line outs feeding a console. No mixing, no gain,
//      no noise added: the path is a straight copy.
//   5. per-track peak levels are published for the meter bridge.
#pragma once

#include "core/TapeStore.h"
#include "core/TapeTransport.h"
#include "hooks/FutureModules.h"

#include <juce_audio_devices/juce_audio_devices.h>

#include <array>
#include <atomic>
#include <memory>

namespace santoyi
{

class TapeMachineEngine : public juce::AudioIODeviceCallback
{
public:
    static constexpr int kNumTracks = 16;
    // Tape resolution: cells per inch of tape. Fixed when the reel is made:
    // 48 kHz at 15 ips -> 3200 cells/in, so 15 ips = 1 cell per sample and
    // 30 ips = 2 cells per sample (both exact, no resampling).
    static constexpr double kCellsPerInch = 48000.0 / 15.0;

    TapeMachineEngine();
    ~TapeMachineEngine() override;

    // ---- transport keys (message thread) ----
    CommandResult play();
    CommandResult record();
    CommandResult stop();
    CommandResult rewind();
    CommandResult fastForward();
    CommandResult setSpeed (TapeSpeed);
    bool loadReel (const ReelSpec&); // fresh, blank reel

    void setArmed (int track, bool armed);
    bool isArmed (int track) const noexcept { return armed_[(size_t) track].load(); }
    int armedCount() const noexcept;

    // Copy of the transport for drawing (taken under the lock).
    TapeTransport transportSnapshot() const;

    // Peak level since the last call, per track (0..1+).
    float takePeak (int track) noexcept { return peaks_[(size_t) track].exchange (0.0f); }

    // When no audio device is running, the UI clock moves the tape instead.
    bool isDeviceRunning() const noexcept { return deviceRunning_.load(); }
    void advanceWithoutAudio (double seconds);

    // Keep the tape's spare-memory pool topped up (call from a non-audio thread).
    void service();

    // Same code path the device callback uses; public so the headless
    // snapshot/demo can push real sample data through the machine.
    void prepare (double sampleRate);
    void processBlock (const float* const* in, int numIn, float* const* out, int numOut, int numSamples) noexcept;

    uint64_t droppedWrites() const noexcept { return tape_ ? tape_->droppedWrites() : 0; }
    int tapeChunksInUse() const noexcept { return tape_ ? tape_->chunksInUse() : 0; }
    double sampleRate() const noexcept { return sampleRate_; }

    // ---- juce::AudioIODeviceCallback ----
    void audioDeviceIOCallbackWithContext (const float* const* inputChannelData, int numInputChannels,
                                           float* const* outputChannelData, int numOutputChannels,
                                           int numSamples, const juce::AudioIODeviceCallbackContext&) override;
    void audioDeviceAboutToStart (juce::AudioIODevice*) override;
    void audioDeviceStopped() override;

private:
    void enteringRoll(); // snap head to the cell grid when the tape starts rolling

    mutable juce::SpinLock lock_;
    TapeTransport transport_;
    std::unique_ptr<TapeStore> tape_;
    std::array<std::atomic<bool>, kNumTracks> armed_ {};
    std::array<std::atomic<float>, kNumTracks> peaks_ {};
    std::array<float, kNumTracks> lastInput_ {}; // previous input sample per track (record head interpolation)
    std::atomic<bool> deviceRunning_ { false };
    double sampleRate_ = 48000.0;

    // TODO(hooks): per-track input stage (tube/preamp model) and the single
    // compressor (LA-2A model) slot in here; see hooks/FutureModules.h.
    ChannelProcessor* inputStage_ = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TapeMachineEngine)
};

} // namespace santoyi
