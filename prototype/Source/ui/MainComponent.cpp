#include "ui/MainComponent.h"
#include "ui/MicPermission.h"

#include <algorithm>
#include <cmath>

namespace santoyi
{

MainComponent::MainComponent (bool liveAudio) : liveAudio_ (liveAudio)
{
    addAndMakeVisible (deck_);
    addAndMakeVisible (session_);
    addAndMakeVisible (mixer_);
    addAndMakeVisible (library_);
    addAndMakeVisible (sequence_);
    addAndMakeVisible (counter_);

    rewKey_.onPress  = [this] { report ("REW",  engine_.rewind()); };
    ffKey_.onPress   = [this] { report ("F FWD", engine_.fastForward()); };
    stopKey_.onPress = [this] { report ("STOP", engine_.returnToStart()); };
    pauseKey_.onPress = [this] { report ("PAUSE", engine_.pause()); };
    playKey_.onPress = [this] { report ("PLAY", engine_.play()); };
    recKey_.setLitColour (juce::Colour (0xffff073a));
    recKey_.onPress = [this]
    {
        const CommandResult r = engine_.record();
        if (r == CommandResult::Ok)
            sequence_.dropStretches();
        report ("REC", r);
    };
    ips15Key_.onPress = [this] { report ("15 IPS", engine_.setSpeed (TapeSpeed::Ips15)); };
    ips30Key_.onPress = [this] { report ("30 IPS", engine_.setSpeed (TapeSpeed::Ips30)); };
    reelKey_.onPress  = [this] { toggleReel(); };
    audioKey_.onPress = [this] { showAudioSetup(); };
    homeKey_.onPress = [this] { setPage (pageHome); };
    sequenceKey_.onPress = [this] { setPage (pageSequence); };
    mixerKey_.onPress = [this] { setPage (pageMixer); };
    fileKey_.onPress = [this]
    {
        fileMenu_ = ! fileMenu_;
        editMenu_ = false;
        saveStep_ = 0;
        layoutOverlays();
    };
    editKey_.onPress = [this]
    {
        editMenu_ = ! editMenu_;
        fileMenu_ = false;
        saveStep_ = 0;
        layoutOverlays();
    };
    editDegradeKey_.onPress = [this] { toggleDegrade(); };
    session_.onDegradeChanged = [this] { syncDegradeKey(); };
    session_.onMessage = [this] (juce::String s) { message_ = std::move (s); refresh (0.0); };
    sequence_.onMessage = [this] (juce::String s) { message_ = std::move (s); refresh (0.0); };
    sequence_.onArm = [this] (int track, bool armed)
    {
        engine_.setArmed (track, armed);
        refresh (0.0);
    };
    sequence_.onRoute = [this] (int track, int input, int monitor, int output)
    {
        engine_.setInputChannel (track, input);
        engine_.setMonitorMode (track, monitor);
        engine_.setOutputBus (track, output);
    };
    mixer_.onGain = [this] (int track, float gain)
    {
        engine_.setGain (track, gain);
    };
    sequence_.onTrackRemoved = [this] (int track)
    {
        engine_.setArmed (track, false);
        engine_.setMonitorMode (track, 0);
        engine_.setOutputBus (track, -3);
        refresh (0.0);
    };
    sequence_.onOpenDevice = [this] (int track) { library_.openFace (track); };
    sequence_.onDeviceCleared = [this] (int track) { library_.clearTrack (track); };
    library_.onToggle = [this]
    {
        if (getWidth() > 0)
            resized();
    };
    library_.onImportAudio = [this] (const juce::File& file) { importAudio (file); };
    sequence_.onTracksChanged = [this] { refresh (0.0); };
    sequence_.onPeaks = [this] (int track, double a, double b, float* mn, float* mx, int n)
    {
        engine_.readPeaks (track, a, b, mn, mx, n);
    };
    sequence_.onCopyRange = [this] (int track, double a, double b, std::vector<float>& dst)
    {
        engine_.copyTape (track, a, b, dst);
    };
    sequence_.onWriteRange = [this] (int track, double startIn, const std::vector<float>& src)
    {
        engine_.service();
        engine_.writeTape (track, startIn, src);
        engine_.service();
    };
    sequence_.onEraseRange = [this] (int track, double a, double b)
    {
        engine_.eraseTape (track, a, b);
        engine_.service();
    };
    sequence_.onLocate = [this] (double positionIn) { return engine_.locate (positionIn); };
    sequence_.publishRoutes();
    saveSetKey_.onPress = [this] { fileMenu_ = false; saveStep_ = 1; layoutOverlays(); };
    newSetKey_.onPress = [this]
    {
        fileMenu_ = false;
        message_ = "Open New DAR 1 Set starts a fresh project. Nothing was erased.";
        layoutOverlays();
        refresh (0.0);
    };
    recentKey_.onPress = [this]
    {
        fileMenu_ = false;
        message_ = "Open Recent. No DAR 1 sets are saved yet.";
        layoutOverlays();
        refresh (0.0);
    };
    exportKey_.onPress = [this]
    {
        fileMenu_ = false;
        message_ = "Export audio. The file is not written yet.";
        layoutOverlays();
        refresh (0.0);
    };
    saveOnlineKey_.onPress = [this]
    {
        fileMenu_ = false;
        message_ = "Save to online account. Log in to Santoyi DAR. Login is not built yet.";
        layoutOverlays();
        refresh (0.0);
    };
    destComputer_.onPress = [this] { saveStep_ = 2; message_ = "Computer. Next question is on screen."; layoutOverlays(); refresh (0.0); };
    destOnline_.onPress = [this] { saveStep_ = 2; message_ = "Online account. Next question is on screen."; layoutOverlays(); refresh (0.0); };
    destBoth_.onPress = [this] { saveStep_ = 2; message_ = "Computer and online. Next question is on screen."; layoutOverlays(); refresh (0.0); };
    updateBoth_.onPress = [this] { saveStep_ = 0; message_ = "Update both copies. The file is not written yet."; layoutOverlays(); refresh (0.0); };
    updateOnline_.onPress = [this] { saveStep_ = 0; message_ = "Update online only. The file is not written yet."; layoutOverlays(); refresh (0.0); };
    syncDegradeKey();

    for (auto* k : { &rewKey_, &ffKey_, &stopKey_, &pauseKey_, &playKey_, &recKey_, &ips15Key_, &ips30Key_, &reelKey_, &audioKey_,
                     &fileKey_, &editKey_, &homeKey_, &sequenceKey_, &mixerKey_,
                     &saveSetKey_, &newSetKey_, &recentKey_, &exportKey_, &saveOnlineKey_,
                     &editDegradeKey_, &destComputer_, &destOnline_, &destBoth_, &updateBoth_, &updateOnline_ })
        addAndMakeVisible (k);
    setPage (pageSequence);
    for (auto* k : { &saveSetKey_, &newSetKey_, &recentKey_, &exportKey_, &saveOnlineKey_, &editDegradeKey_,
                     &destComputer_, &destOnline_, &destBoth_, &updateBoth_, &updateOnline_ })
        k->setVisible (false);
    audioKey_.setEnabled (liveAudio_);

    if (liveAudio_)
        startLiveAudio();

    setSize (1360, 820);
    setWantsKeyboardFocus (true);
    addMouseListener (this, true);
    refresh (0.0);
}

void MainComponent::startLiveAudio()
{
    message_ = "IN: allow mic";
    juce::Component::SafePointer<MainComponent> safe (this);
    requestMicrophone ([safe] (bool granted)
    {
        juce::MessageManager::callAsync ([safe, granted]
        {
            if (safe != nullptr)
                safe->finishLiveAudio (granted);
        });
    });
}

void MainComponent::finishLiveAudio (bool granted)
{
    if (! granted)
    {
        message_ = "IN: microphone blocked";
        lastTick_ = juce::Time::getMillisecondCounterHiRes() * 0.001;
        startTimerHz (30);
        refresh (0.0);
        return;
    }

    // Up to 16 ins and 16 outs. The OS default input is what opens.
    const auto err = deviceManager_.initialise (16, 16, nullptr, true);
    if (err.isNotEmpty())
    {
        auto flat = err.replaceCharacter ('\n', ' ');
        if (flat.length() > 42)
            flat = flat.substring (0, 42);
        message_ = "IN: " + flat;
    }
    else
    {
        const auto setup = deviceManager_.getAudioDeviceSetup();
        auto* dev = deviceManager_.getCurrentAudioDevice();
        const int n = dev != nullptr ? dev->getActiveInputChannels().countNumberOfSetBits() : 0;
        if (n <= 0)
        {
            message_ = "IN: no input";
        }
        else
        {
            juce::String name = setup.inputDeviceName.isNotEmpty()
                                    ? setup.inputDeviceName
                                    : (dev != nullptr ? dev->getName() : juce::String ("input"));
            if (name.length() > 28)
                name = name.substring (0, 28);
            message_ = "IN: " + name + " " + juce::String (n) + "ch";
        }
        deviceManager_.addAudioCallback (&engine_);
    }

    lastTick_ = juce::Time::getMillisecondCounterHiRes() * 0.001;
    startTimerHz (30);
    refresh (0.0);
}

MainComponent::~MainComponent()
{
    removeMouseListener (this);
    stopTimer();
    deviceManager_.removeAudioCallback (&engine_);
    deviceManager_.closeAudioDevice();
}

void MainComponent::report (const char* what, CommandResult r)
{
    message_ = juce::String (what) + ": " + toString (r);
    refresh (0.0);
}

void MainComponent::syncDegradeKey()
{
    const bool on = session_.degradeOn();
    editDegradeKey_.setLit (on);
    editDegradeKey_.setLabel (on ? "DEGRADATION: ON" : "DEGRADATION: OFF");
}

void MainComponent::toggleDegrade()
{
    session_.setDegrade (! session_.degradeOn());
    syncDegradeKey();
    message_ = session_.degradeOn() ? "Degradation mode on." : "Degradation mode off. Stock mode does not wear.";
    refresh (0.0);
}

void MainComponent::toggleReel()
{
    const auto cur = engine_.transportSnapshot().reel();
    const auto next = cur.flangeDiameterIn > 12.0 ? reel10in2500ft() : reel14in5000ft();
    const bool ok = engine_.loadReel (next);
    if (ok)
        sequence_.dropStretches();
    message_ = ok ? juce::String ("loaded blank ") + next.name
                  : juce::String ("REEL: stop the tape to change reels");
    refresh (0.0);
}

void MainComponent::importAudio (const juce::File& file)
{
    juce::AudioFormatManager formats;
    formats.registerBasicFormats();
    std::unique_ptr<juce::AudioFormatReader> reader (formats.createReaderFor (file));
    if (reader == nullptr || reader->numChannels <= 0 || reader->sampleRate <= 0.0 || reader->lengthInSamples <= 0)
        return;

    const auto transport = engine_.transportSnapshot();
    const double ips = transport.speedIps();
    const double cellRate = ips * TapeMachineEngine::kCellsPerInch;
    if (! (cellRate > 0.0) || ! (ips > 0.0))
        return;

    const double remainSec = (transport.tapeLengthIn() - transport.positionIn()) / ips;
    if (! (remainSec > 0.0))
        return;

    const double fileSec = (double) reader->lengthInSamples / reader->sampleRate;
    const double takeSec = std::min (fileSec, remainSec + 1.0);
    const auto outCount = (int64_t) std::llround (takeSec * cellRate);
    if (outCount <= 0)
        return;

    const int channels = (int) reader->numChannels;
    const float inv = 1.0f / (float) channels;
    std::vector<float> cells;
    cells.reserve ((size_t) outCount);

    auto mix = [&] (const juce::AudioBuffer<float>& buf, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            float s = 0.0f;
            for (int c = 0; c < channels; ++c)
                s += buf.getSample (c, i);
            cells.push_back (s * inv);
        }
    };

    const bool sameRate = std::abs (reader->sampleRate - cellRate) < 0.5;
    if (sameRate)
    {
        juce::AudioBuffer<float> block (channels, 4096);
        int64_t pos = 0;
        while ((int64_t) cells.size() < outCount && pos < reader->lengthInSamples)
        {
            const int n = (int) std::min<int64_t> ({ (int64_t) 4096,
                                                     outCount - (int64_t) cells.size(),
                                                     reader->lengthInSamples - pos });
            if (n <= 0)
                break;
            reader->read (block.getArrayOfWritePointers(), channels, pos, n);
            mix (block, n);
            pos += n;
        }
    }
    else
    {
        juce::AudioFormatReaderSource source (reader.get(), false);
        juce::ResamplingAudioSource resampler (&source, false, channels);
        resampler.setResamplingRatio (reader->sampleRate / cellRate);
        resampler.prepareToPlay (4096, cellRate);

        juce::AudioBuffer<float> block (channels, 4096);
        while ((int64_t) cells.size() < outCount)
        {
            const int n = (int) std::min<int64_t> (4096, outCount - (int64_t) cells.size());
            block.clear();
            juce::AudioSourceChannelInfo info (&block, 0, n);
            resampler.getNextAudioBlock (info);
            mix (block, n);
        }
        resampler.releaseResources();
    }

    sequence_.importCells (cells);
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
    if (! grabbedFocus_ && ! sequence_.isEditing())
    {
        grabbedFocus_ = true;
        grabKeyboardFocus();
    }

    const double now = juce::Time::getMillisecondCounterHiRes() * 0.001;
    const double dt = juce::jlimit (0.0, 0.25, now - lastTick_);
    lastTick_ = now;
    if (! engine_.isDeviceRunning())
        engine_.advanceWithoutAudio (dt); // no device: the UI clock moves the tape
    engine_.service();
    refresh (dt);
}

void MainComponent::followInterface()
{
    if (! liveAudio_)
        return;

    auto* dev = deviceManager_.getCurrentAudioDevice();
    const juce::String name = dev != nullptr ? dev->getName() : juce::String();

    if (dev != nullptr && name != engagedDevice_)
    {
        const int want = juce::jlimit (0, 16, dev->getInputChannelNames().size());
        juce::BigInteger bits;
        if (want > 0)
            bits.setRange (0, want, true);
        auto setup = deviceManager_.getAudioDeviceSetup();
        const bool already = dev->getActiveInputChannels() == bits || setup.inputChannels == bits;
        engagedDevice_ = name;
        if (want > 0 && ! already)
        {
            setup.inputChannels = bits;
            setup.useDefaultInputChannels = false;
            deviceManager_.setAudioDeviceSetup (setup, true);
            dev = deviceManager_.getCurrentAudioDevice();
        }
    }
    else if (dev == nullptr)
    {
        engagedDevice_.clear();
    }

    juce::StringArray names;
    if (dev != nullptr)
    {
        const auto all = dev->getInputChannelNames();
        const auto active = dev->getActiveInputChannels();
        for (int i = 0; i < all.size(); ++i)
        {
            if (! active[i])
                continue;
            const auto num = juce::String (i + 1);
            auto n = all[i].trim();
            if (n.isEmpty())
                n = "IN " + num;
            else if (! n.containsWholeWord (num))
                n = num + "  " + n;
            names.add (n);
        }
    }
    sequence_.setInputNames (names);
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
        sequence_.setArmedDisplay (i, armed[(size_t) i]);
    }

    followInterface();
    mixer_.setLevels (meterLevels_);
    library_.setLevels (meterLevels_);
    deck_.update (t, armed);
    sequence_.setClock (t.positionIn(), t.tapeLengthIn(), t.speedIps());
    counter_.update (t, message_);

    const auto st = t.state();
    if (wasRecording_ && st != TransportState::Recording && session_.degradeOn())
        session_.countOneRecording();
    wasRecording_ = st == TransportState::Recording;
    rewKey_.setLit (st == TransportState::Rewinding);
    ffKey_.setLit (st == TransportState::FastForwarding);
    const bool parked = st == TransportState::Stopped && t.positionIn() < 0.01;
    stopKey_.setLit (parked);
    pauseKey_.setLit (st == TransportState::Stopped && ! parked);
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
    g.drawText ("SANTOYI DAR", 14, 8, 220, 22, juce::Justification::centredLeft);
    g.setFont (style::mono (11.0f));
    g.drawText ("LINES ONLY. YOUR DRAWINGS REPLACE THIS.", 14, 28, 420, 14, juce::Justification::centredLeft);

    if (saveStep_ == 0)
        return;

    auto box = getLocalBounds().withSizeKeepingCentre (760, 150);
    g.setColour (style::paper);
    g.fillRect (box);
    g.setColour (style::ink);
    g.drawRect (box.toFloat(), 1.0f);
    g.setFont (style::mono (13.0f));
    const char* q = saveStep_ == 1
                        ? "Would you like to save these files on your computer, on your online account, or both?"
                        : "Would you like to update both of these files on your computer and online, or only online?";
    g.drawFittedText (q, box.reduced (16, 12).removeFromTop (48), juce::Justification::centredLeft, 3);
}

void MainComponent::layoutOverlays()
{
    const bool menu = fileMenu_;
    saveSetKey_.setVisible (menu);
    newSetKey_.setVisible (menu);
    recentKey_.setVisible (menu);
    exportKey_.setVisible (menu);
    saveOnlineKey_.setVisible (menu);
    editDegradeKey_.setVisible (editMenu_);
    destComputer_.setVisible (saveStep_ == 1);
    destOnline_.setVisible (saveStep_ == 1);
    destBoth_.setVisible (saveStep_ == 1);
    updateBoth_.setVisible (saveStep_ == 2);
    updateOnline_.setVisible (saveStep_ == 2);

    auto m = fileKey_.getBounds().translated (0, fileKey_.getHeight() + 2);
    m.setWidth (230);
    saveSetKey_.setBounds (m.getX(), m.getY(), 250, 28);
    newSetKey_.setBounds (m.getX(), m.getY() + 28, 250, 28);
    recentKey_.setBounds (m.getX(), m.getY() + 56, 250, 28);
    exportKey_.setBounds (m.getX(), m.getY() + 84, 250, 28);
    saveOnlineKey_.setBounds (m.getX(), m.getY() + 112, 250, 28);

    auto em = editKey_.getBounds().translated (0, editKey_.getHeight() + 2);
    editDegradeKey_.setBounds (em.getX(), em.getY(), 230, 28);

    auto box = getLocalBounds().withSizeKeepingCentre (760, 150);
    auto keys = box.reduced (16).removeFromBottom (36);
    const int w = 140;
    destComputer_.setBounds (keys.removeFromLeft (w));
    keys.removeFromLeft (10);
    destOnline_.setBounds (keys.removeFromLeft (w));
    keys.removeFromLeft (10);
    destBoth_.setBounds (keys.removeFromLeft (w));
    keys = box.reduced (16).removeFromBottom (36);
    updateBoth_.setBounds (keys.removeFromLeft (160));
    keys.removeFromLeft (10);
    updateOnline_.setBounds (keys.removeFromLeft (160));
    repaint();
}

void MainComponent::setPage (int page)
{
    page_ = page;
    homeKey_.setLit (page == pageHome);
    sequenceKey_.setLit (page == pageSequence);
    mixerKey_.setLit (page == pageMixer);
    const bool home = page == pageHome;
    session_.setVisible (home);
    deck_.setVisible (home);
    sequence_.setVisible (page == pageSequence);
    library_.setVisible (page == pageSequence);
    mixer_.setVisible (page == pageMixer);
    if (page == pageSequence && ! sequence_.isEditing())
        grabKeyboardFocus();
    if (getWidth() > 0)
        resized();
}

void MainComponent::resized()
{
    auto r = getLocalBounds().reduced (12);
    auto header = r.removeFromTop (46);
    audioKey_.setBounds (header.removeFromRight (130).reduced (0, 8));
    header.removeFromRight (8);
    reelKey_.setBounds (header.removeFromRight (200).reduced (0, 8));
    header.removeFromRight (8);
    ips30Key_.setBounds (header.removeFromRight (78).reduced (0, 8));
    header.removeFromRight (4);
    ips15Key_.setBounds (header.removeFromRight (78).reduced (0, 8));
    header.removeFromRight (12);
    editKey_.setBounds (header.removeFromRight (70).reduced (0, 8));
    header.removeFromRight (4);
    fileKey_.setBounds (header.removeFromRight (70).reduced (0, 8));

    r.removeFromTop (4);
    auto pages = r.removeFromTop (32);
    homeKey_.setBounds (pages.removeFromLeft (110).reduced (0, 2));
    pages.removeFromLeft (4);
    sequenceKey_.setBounds (pages.removeFromLeft (130).reduced (0, 2));
    pages.removeFromLeft (4);
    mixerKey_.setBounds (pages.removeFromLeft (110).reduced (0, 2));

    r.removeFromTop (4);
    auto bottom = r.removeFromBottom (64);
    r.removeFromBottom (4);

    if (page_ == pageHome)
    {
        session_.setBounds (r.removeFromTop (196));
        r.removeFromTop (4);
        deck_.setBounds (r);
    }
    else if (page_ == pageSequence)
    {
        const int libW = library_.isOpen() ? LibraryDrawer::kOpen : LibraryDrawer::kClosed;
        library_.setBounds (r.removeFromLeft (libW));
        r.removeFromLeft (4);
        sequence_.setBounds (r);
    }
    else
    {
        mixer_.setBounds (r);
    }

    counter_.setBounds (bottom.removeFromLeft (700));
    bottom.removeFromLeft (20);
    const int kw = juce::jmin (130, (bottom.getWidth() - 5 * 10) / 6);
    for (auto* k : { &rewKey_, &ffKey_, &stopKey_, &pauseKey_, &playKey_, &recKey_ })
    {
        k->setBounds (bottom.removeFromLeft (kw).reduced (0, 10));
        bottom.removeFromLeft (10);
    }
    layoutOverlays();
}

void MainComponent::mouseDown (const juce::MouseEvent& e)
{
    for (auto* c = e.eventComponent; c != nullptr; c = c->getParentComponent())
        if (dynamic_cast<juce::TextEditor*> (c) != nullptr)
            return;

    if (sequence_.isEditing())
        return;

    grabKeyboardFocus();
}

bool MainComponent::keyPressed (const juce::KeyPress& key)
{
    if (auto* focused = juce::Component::getCurrentlyFocusedComponent())
    {
        for (auto* c = focused; c != nullptr; c = c->getParentComponent())
            if (dynamic_cast<juce::TextEditor*> (c) != nullptr && isParentOf (c))
                return false;
    }

    const auto mods = key.getModifiers();
    const int code = key.getKeyCode();
    const auto ch = (int) juce::CharacterFunctions::toUpperCase (key.getTextCharacter());

    auto letter = [&] (int upper)
    {
        return code == upper || code == upper + 32 || ch == upper;
    };

    if (mods.isCommandDown() && ! mods.isAltDown())
    {
        if (letter ((int) 'C')) { sequence_.copySelection(); return true; }
        if (letter ((int) 'X')) { sequence_.cutSelection(); return true; }
        if (letter ((int) 'V')) { sequence_.pasteClipboard(); return true; }
        if (letter ((int) 'D')) { sequence_.duplicateSelection(); return true; }
    }

    const bool space = code == juce::KeyPress::spaceKey || key.getTextCharacter() == ' ';
    if (space && ! mods.isCommandDown() && ! mods.isCtrlDown() && ! mods.isAltDown())
    {
        if (engine_.transportSnapshot().state() == TransportState::Stopped)
            report ("PLAY", engine_.play());
        return true;
    }

    return false;
}

} // namespace santoyi
