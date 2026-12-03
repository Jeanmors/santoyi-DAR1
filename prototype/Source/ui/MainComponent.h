// Santoyi DAR — main window: meter bridge, deck, counter, transport keys.
#pragma once

#include "engine/TapeMachineEngine.h"
#include "ui/MachineView.h"
#include "ui/PanelKey.h"

#include <juce_audio_utils/juce_audio_utils.h>

namespace santoyi
{

class MainComponent : public juce::Component, private juce::Timer
{
public:
    // liveAudio = false for headless snapshots (no device is opened).
    explicit MainComponent (bool liveAudio);
    ~MainComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;

    TapeMachineEngine& engine() noexcept { return engine_; }

    // Pull state from the engine into the drawings. dt = seconds since last
    // refresh (meter release ballistics).
    void refresh (double dt);

private:
    void timerCallback() override;
    void report (const char* what, CommandResult r);
    void showAudioSetup();
    void toggleReel();

    juce::AudioDeviceManager deviceManager_;
    TapeMachineEngine engine_;
    const bool liveAudio_;

    MeterBridge meters_;
    DeckView deck_;
    CounterView counter_;
    std::array<std::unique_ptr<PanelKey>, kTracks> armKeys_;
    PanelKey rewKey_ { "REW" }, ffKey_ { "F FWD" }, stopKey_ { "STOP" }, playKey_ { "PLAY" }, recKey_ { "REC" };
    PanelKey ips15Key_ { "15 IPS" }, ips30Key_ { "30 IPS" }, reelKey_ { "REEL" }, audioKey_ { "AUDIO SETUP" };

    std::array<float, kTracks> meterLevels_ {};
    juce::String message_;
    double lastTick_ = 0.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};

} // namespace santoyi
