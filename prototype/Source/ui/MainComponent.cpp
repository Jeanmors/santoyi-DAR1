#include "ui/MainComponent.h"

#include <cmath>

namespace santoyi
{

MainComponent::MainComponent (bool liveAudio) : liveAudio_ (liveAudio)
{
    addAndMakeVisible (meters_);
    addAndMakeVisible (deck_);
    addAndMakeVisible (counter_);

    for (int t = 0; t < kTracks; ++t)
    {
        armKeys_[(size_t) t] = std::make_unique<PanelKey> ("ARM");
        auto* k = armKeys_[(size_t) t].get();
        k->onPress = [this, t] { engine_.setArmed (t, ! engine_.isArmed (t)); refresh (0.0); };
        meters_.addAndMakeVisible (k);
    }

    rewKey_.onPress  = [this] { report ("REW",  engine_.rewind()); };
    ffKey_.onPress   = [this] { report ("F FWD", engine_.fastForward()); };
    stopKey_.onPress = [this] { report ("STOP", engine_.stop()); };
    playKey_.onPress = [this] { report ("PLAY", engine_.play()); };
    recKey_.onPress  = [this] { report ("REC",  engine_.record()); };
    ips15Key_.onPress = [this] { report ("15 IPS", engine_.setSpeed (TapeSpeed::Ips15)); };
    ips30Key_.onPress = [this] { report ("30 IPS", engine_.setSpeed (TapeSpeed::Ips30)); };
    reelKey_.onPress  = [this] { toggleReel(); };
    audioKey_.onPress = [this] { showAudioSetup(); };

    for (auto* k : { &rewKey_, &ffKey_, &stopKey_, &playKey_, &recKey_, &ips15Key_, &ips30Key_, &reelKey_, &audioKey_ })
        addAndMakeVisible (k);
    audioKey_.setEnabled (liveAudio_);

    if (liveAudio_)
    {
        // Up to 16 ins / 16 outs on whatever interface the OS offers. Class-
        // compliant USB interfaces show up through CoreAudio / WASAPI / ALSA;
        // ASIO on Windows needs the Steinberg ASIO SDK (not enabled here).
        const auto err = deviceManager_.initialise (16, 16, nullptr, true);
        message_ = err.isEmpty() ? "audio: " + (deviceManager_.getCurrentAudioDevice() != nullptr
                                                  ? deviceManager_.getCurrentAudioDevice()->getName() : juce::String ("none"))
                                 : "audio: " + err;
        deviceManager_.addAudioCallback (&engine_);
        lastTick_ = juce::Time::getMillisecondCounterHiRes() * 0.001;
        startTimerHz (30);
    }

    setSize (1600, 1000);
    refresh (0.0);
}

MainComponent::~MainComponent()
{
    stopTimer();
    deviceManager_.removeAudioCallback (&engine_);
    deviceManager_.closeAudioDevice();
}

void MainComponent::report (const char* what, CommandResult r)
{
    message_ = juce::String (what) + ": " + toString (r);
    refresh (0.0);
}

void MainComponent::toggleReel()
{
    const auto cur = engine_.transportSnapshot().reel();
    const auto next = cur.flangeDiameterIn > 12.0 ? reel10in2500ft() : reel14in5000ft();
    message_ = engine_.loadReel (next) ? juce::String ("loaded blank ") + next.name
                                       : juce::String ("REEL: stop the tape to change reels");
    refresh (0.0);
}

void MainComponent::showAudioSetup()
{
    auto* selector = new juce::AudioDeviceSelectorComponent (deviceManager_, 0, 16, 0, 16, false, false, false, false);
    selector->setSize (560, 480);
    juce::DialogWindow::LaunchOptions o;
    o.content.setOwned (selector);
    o.dialogTitle = "Audio device";
    o.dialogBackgroundColour = style::paper;
    o.useNativeTitleBar = true;
    o.resizable = false;
    o.launchAsync();
}

void MainComponent::timerCallback()
{
    const double now = juce::Time::getMillisecondCounterHiRes() * 0.001;
    const double dt = juce::jlimit (0.0, 0.25, now - lastTick_);
    lastTick_ = now;
    if (! engine_.isDeviceRunning())
        engine_.advanceWithoutAudio (dt); // no device: the UI clock moves the tape
    engine_.service();
    refresh (dt);
}

void MainComponent::refresh (double dt)
{
    const auto t = engine_.transportSnapshot();
    std::array<bool, kTracks> armed {};
    // Meter release: 20 dB per second fall, instant attack.
    const float release = (float) std::pow (10.0, -20.0 * dt / 20.0);
    for (int i = 0; i < kTracks; ++i)
    {
        armed[(size_t) i] = engine_.isArmed (i);
        const float p = engine_.takePeak (i);
        meterLevels_[(size_t) i] = juce::jmax (p, meterLevels_[(size_t) i] * release);
        armKeys_[(size_t) i]->setLit (armed[(size_t) i]);
    }

    meters_.update (meterLevels_, armed, t.state() == TransportState::Recording);
    deck_.update (t, armed);
    counter_.update (t, message_);

    const auto st = t.state();
    rewKey_.setLit (st == TransportState::Rewinding);
    ffKey_.setLit (st == TransportState::FastForwarding);
    stopKey_.setLit (st == TransportState::Stopped);
    playKey_.setLit (st == TransportState::Playing || st == TransportState::Recording);
    recKey_.setLit (st == TransportState::Recording);
    ips15Key_.setLit (t.speed() == TapeSpeed::Ips15);
    ips30Key_.setLit (t.speed() == TapeSpeed::Ips30);
    reelKey_.setLabel (juce::String ("REEL ") + t.reel().name);
}

void MainComponent::paint (juce::Graphics& g)
{
    g.fillAll (style::paper);
    g.setColour (style::ink);
    g.setFont (style::mono (15.0f, true));
    g.drawText ("SANTOYI DAR  /  DIGITAL AUDIO REEL", 14, 10, 520, 22, juce::Justification::centredLeft);
    g.setFont (style::mono (12.0f));
    g.drawText ("PROTOTYPE 0.1 - STRUCTURAL SCAFFOLD, NOT FINAL ARTWORK - 2 IN / 16 TRACK", 14, 30, 760, 16,
                juce::Justification::centredLeft);
}

void MainComponent::resized()
{
    auto r = getLocalBounds().reduced (12);
    auto header = r.removeFromTop (42);
    audioKey_.setBounds (header.removeFromRight (150).reduced (0, 4));
    header.removeFromRight (10);
    reelKey_.setBounds (header.removeFromRight (230).reduced (0, 4));
    header.removeFromRight (10);
    ips30Key_.setBounds (header.removeFromRight (90).reduced (0, 4));
    header.removeFromRight (6);
    ips15Key_.setBounds (header.removeFromRight (90).reduced (0, 4));

    r.removeFromTop (6);
    meters_.setBounds (r.removeFromTop (230));
    for (int t = 0; t < kTracks; ++t)
        armKeys_[(size_t) t]->setBounds (meters_.armKeyBounds (t));

    r.removeFromTop (8);
    auto bottom = r.removeFromBottom (86);
    r.removeFromBottom (8);
    deck_.setBounds (r);

    counter_.setBounds (bottom.removeFromLeft (700));
    bottom.removeFromLeft (20);
    const int kw = juce::jmin (130, (bottom.getWidth() - 4 * 10) / 5);
    for (auto* k : { &rewKey_, &ffKey_, &stopKey_, &playKey_, &recKey_ })
    {
        k->setBounds (bottom.removeFromLeft (kw).reduced (0, 10));
        bottom.removeFromLeft (10);
    }
}

} // namespace santoyi
