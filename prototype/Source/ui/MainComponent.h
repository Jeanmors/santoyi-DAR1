// Santoyi DAR — main window: deck, counter, transport keys.
#pragma once

#include "engine/TapeMachineEngine.h"
#include "ui/FacePanels.h"
#include "ui/MachineView.h"
#include "ui/PanelKey.h"

#include <juce_audio_utils/juce_audio_utils.h>

namespace santoyi
{

class MainComponent : public juce::Component,
                      public juce::DragAndDropContainer,
                      private juce::Timer
{
public:
    // liveAudio = false for headless snapshots (no device is opened).
    explicit MainComponent (bool liveAudio);
    ~MainComponent() override;

    void paint (juce::Graphics&) override;
    void resized() override;
    bool keyPressed (const juce::KeyPress&) override;
    void mouseDown (const juce::MouseEvent&) override;

    TapeMachineEngine& engine() noexcept { return engine_; }

    // Pull state from the engine into the drawings. dt = seconds since last
    // refresh (meter release ballistics).
    void refresh (double dt);

private:
    void timerCallback() override;
    void startLiveAudio();
    void finishLiveAudio (bool granted);
    void report (const char* what, CommandResult r);
    void showAudioSetup();
    void toggleReel();
    void toggleDegrade();
    void syncDegradeKey();
    void layoutOverlays();
    void setPage (int page);
    void followInterface();
    void importAudio (const juce::File& file);

    enum { pageHome = 0, pageSequence = 1, pageMixer = 2 };

    juce::AudioDeviceManager deviceManager_;
    juce::String engagedDevice_;
    TapeMachineEngine engine_;
    const bool liveAudio_;

    DeckView deck_;
    CounterView counter_;
    PanelKey rewKey_ { "REW" }, ffKey_ { "F FWD" }, stopKey_ { "STOP" }, pauseKey_ { "PAUSE" }, playKey_ { "PLAY" }, recKey_ { "REC" };
    PanelKey ips15Key_ { "15 IPS" }, ips30Key_ { "30 IPS" }, reelKey_ { "REEL" }, audioKey_ { "AUDIO SETUP" };
    PanelKey fileKey_ { "FILE" }, editKey_ { "EDIT" };
    PanelKey homeKey_ { "HOME" }, sequenceKey_ { "SEQUENCE" }, mixerKey_ { "MIXER" };
    PanelKey saveSetKey_ { "SAVE DAR 1 SET" }, newSetKey_ { "OPEN NEW DAR 1 SET" }, recentKey_ { "OPEN RECENT" };
    PanelKey exportKey_ { "EXPORT AUDIO" }, saveOnlineKey_ { "SAVE TO ONLINE ACCOUNT" };
    PanelKey editDegradeKey_ { "DEGRADATION" };
    PanelKey destComputer_ { "COMPUTER" }, destOnline_ { "ONLINE" }, destBoth_ { "BOTH" };
    PanelKey updateBoth_ { "BOTH COPIES" }, updateOnline_ { "ONLINE ONLY" };
    SessionStrip session_;
    MixerBridge mixer_;
    LibraryDrawer library_;
    SequenceCanvas sequence_;
    int page_ = pageSequence;

    std::array<float, kTracks> meterLevels_ {};
    juce::String message_;
    double lastTick_ = 0.0;
    bool wasRecording_ = false;
    bool grabbedFocus_ = false;
    bool fileMenu_ = false;
    bool editMenu_ = false;
    int saveStep_ = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};

} // namespace santoyi
