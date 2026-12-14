// Santoyi DAR — the 16-track tape machine audio engine.
//
// Sits between juce::AudioDeviceManager and the core model. Each audio block:
//   1. advance the transport by exactly numSamples / sampleRate seconds,
//   2. RECORD: armed tracks take their input channel and are written onto the
//      tape at the head position (overwrite; no undo),
//   3. PLAY/RECORD: un-armed tracks are read back off the tape,
//   4. each track goes to the output chosen for it. Untouched, that is line
//      output n (track n -> output n mod outs). Master adds the track onto
//      outputs 1 and 2. The mixer bar scales that contribution after the
//      meter tap. Untouched, the bar is unity. Playback is not a straight
//      copy: the tape path colors it. The samples stored on the tape stay
//      the recording. A loud master sum eases off once. A direct out stays linear.
//   5. per-track peak levels are published for the meter bridge.
#pragma once

#include "core/TapeStore.h"
#include "core/TapeTransport.h"
#include "engine/TapePath.h"
#include "hooks/FutureModules.h"

#include <juce_audio_devices/juce_audio_devices.h>

#include <array>
#include <atomic>
#include <memory>
#include <vector>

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
    CommandResult stop();      // brakes. The playhead stays.
    CommandResult pause();     // same brake. The PAUSE key.
    CommandResult returnToStart(); // STOP key: brake, then back to the head of the reel.
    // Jump the head. Stopped or playing only. Recording and wind refuse it.
    bool locate (double positionIn);
    CommandResult rewind();
    CommandResult fastForward();
    CommandResult setSpeed (TapeSpeed);
    bool loadReel (const ReelSpec&); // fresh, blank reel

    void setArmed (int track, bool armed);
    bool isArmed (int track) const noexcept { return armed_[(size_t) track].load(); }
    int armedCount() const noexcept;

    // Record routing. Sentinels keep the old path, so a caller that never
    // sets these hears the same machine as before:
    //   input  -1 = device input (track % number of inputs)
    //   monitor -1 = an armed track hears its input while stopped or recording
    //   output -2 = device output (track % number of outputs)
    // monitor 0 is off (tape only), 1 is auto, 2 is input.
    // output -1 is master (outputs 1 and 2). output -3 is nowhere.
    // output >= 0 is that device output, when the device has it.
    void setInputChannel (int track, int channel) noexcept;
    int inputChannel (int track) const noexcept;
    void setMonitorMode (int track, int mode) noexcept;
    int monitorMode (int track) const noexcept;
    void setOutputBus (int track, int bus) noexcept;
    int outputBus (int track) const noexcept;

    // Mixer bar. 1 is unity (as loud as the tape). 0 is silence. No boost.
    // The meter tap is taken before this scale.
    void setGain (int track, float gain) noexcept;
    float gain (int track) const noexcept;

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

    // Tape reads and edits for the sequence page. Real cells only.
    // The wave is the stored recording. Tape color is applied on playback, not here.
    void readPeaks (int track, double startIn, double endIn, float* mins, float* maxs, int count) const;
    void copyTape (int track, double startIn, double endIn, std::vector<float>& dst) const;
    void writeTape (int track, double startIn, const std::vector<float>& src);
    void eraseTape (int track, double startIn, double endIn);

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
    std::array<std::atomic<int>, kNumTracks> inputChannel_ {};
    std::array<std::atomic<int>, kNumTracks> monitorMode_ {};
    std::array<std::atomic<int>, kNumTracks> outputBus_ {};
    std::array<std::atomic<float>, kNumTracks> gain_ {};
    std::array<std::atomic<float>, kNumTracks> peaks_ {};
    std::array<float, kNumTracks> lastInput_ {}; // previous input sample per track (record head interpolation)
    std::array<tape_detail::Voice, kNumTracks> voice_ {};
    std::array<float, 8192> master_ {}; // mix-bus sum, before the bus curve
    std::atomic<bool> deviceRunning_ { false };
    double sampleRate_ = 48000.0;
    double pathSampleRate_ = 0.0;
    double pathIps_ = -1.0;
    double resumeCell_ = 0.0;
    bool resumeValid_ = false;

    // TODO(hooks): per-track input stage (tube/preamp model) and the single
    // compressor (LA-2A model) slot in here; see hooks/FutureModules.h.
    ChannelProcessor* inputStage_ = nullptr;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TapeMachineEngine)
};

} // namespace santoyi
