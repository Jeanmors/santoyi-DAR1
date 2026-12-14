// Santoyi DAR — application entry.
//
//   SantoyiDAR                                   normal desktop app
//   SantoyiDAR --snapshot out.png                render the window to PNG and exit
//   SantoyiDAR --snapshot out.png --demo-play    first run a scripted session
//                                                (wind, record synthetic input on
//                                                10 tracks, rewind, play back)
//                                                and snapshot mid-play
//   SantoyiDAR --snapshot out.png --demo-record  same, snapshot mid-record
//   add --reel-10in to load a 10.5 in / 2500 ft reel instead of 14 in / 5000 ft
#include "ui/MainComponent.h"

#include <cmath>
#include <cstdio>

using namespace santoyi;

namespace
{
void logState (const char* label, const TapeTransport& t)
{
    std::printf ("[%s] state=%s speed=%d ips pos=%.1f in (%.2f ft) counter=%.2f s  supply r=%.3f in %.1f rpm  takeup r=%.3f in %.1f rpm\n",
                 label, toString (t.state()), (int) t.speedIps(), t.positionIn(), t.positionIn() / 12.0, t.counterSeconds(),
                 t.supplyRadiusIn(), std::abs (t.supplyRpm()), t.takeupRadiusIn(), std::abs (t.takeupRpm()));
}

// Scripted session through the real engine code path (processBlock), with a
// synthetic 16-channel input standing in for an audio interface.
void runDemo (TapeMachineEngine& e, bool stopMidRecord)
{
    constexpr double sr = 48000.0;
    constexpr int block = 480, nIn = 16, nOut = 16; // track k -> line out k
    e.prepare (sr);

    std::vector<std::vector<float>> in (nIn, std::vector<float> (block, 0.0f)), out (nOut, std::vector<float> (block, 0.0f));
    std::vector<const float*> inPtr; std::vector<float*> outPtr;
    for (auto& v : in) inPtr.push_back (v.data());
    for (auto& v : out) outPtr.push_back (v.data());
    int64_t n = 0;
    auto fillInput = [&] (bool silent)
    {
        for (int c = 0; c < nIn; ++c)
        {
            const double amp = std::pow (10.0, (-3.0 - 2.5 * c) / 20.0);
            const double f = 110.0 * (c + 1);
            for (int i = 0; i < block; ++i)
                in[(size_t) c][(size_t) i] = silent ? 0.0f : (float) (amp * std::sin (2.0 * kPi * f * (double) (n + i) / sr));
        }
        n += block;
    };
    double verifyErr = 0.0; int64_t verifyCount = 0;
    double recStartCell = 0.0, playCell = 0.0; int64_t recN0 = 0;
    bool verify = false;
    auto run = [&] (double seconds, bool silent)
    {
        for (int b = 0; b < (int) std::lround (seconds * sr / block); ++b)
        {
            fillInput (silent);
            e.processBlock (inPtr.data(), nIn, outPtr.data(), nOut, block);
            e.service();
            if (verify) // compare track 1's line out with what was fed in while recording
            {
                for (int i = 0; i < block; ++i)
                {
                    playCell += 2.0; // 30 ips at 48 kHz = 2 cells per sample
                    const auto idx = (int64_t) std::llround ((playCell - recStartCell) / 2.0) - 1 + recN0;
                    const float expect = (float) (std::pow (10.0, -3.0 / 20.0) * std::sin (2.0 * kPi * 110.0 * (double) idx / sr));
                    verifyErr = std::max (verifyErr, (double) std::abs (out[0][(size_t) i] - expect));
                    ++verifyCount;
                }
            }
        }
    };

    logState ("load", e.transportSnapshot());
    std::printf ("[demo] RECORD with nothing armed -> %s\n", toString (e.record()));

    e.fastForward();
    while (e.transportSnapshot().positionIn() < 1500.0 * 12.0)
        e.advanceWithoutAudio (0.05);
    logState ("wound", e.transportSnapshot());
    e.stop();

    for (int t = 0; t < 10; ++t) e.setArmed (t, true);
    std::printf ("[demo] armed tracks 1-10; RECORD -> %s\n", toString (e.record()));
    const double recStart = e.transportSnapshot().positionIn();
    recStartCell = recStart * TapeMachineEngine::kCellsPerInch;
    recN0 = n;
    run (stopMidRecord ? 6.0 : 10.0, false);
    logState ("recording", e.transportSnapshot());
    if (stopMidRecord)
        return;

    e.stop();
    for (int t = 6; t < 10; ++t) e.setArmed (t, false);
    e.rewind();
    while (e.transportSnapshot().positionIn() > recStart + 60.0 && e.transportSnapshot().state() == TransportState::Rewinding)
        e.advanceWithoutAudio (0.005);
    e.stop();
    logState ("rewound", e.transportSnapshot());
    std::printf ("[demo] PLAY -> %s\n", toString (e.play()));
    playCell = e.transportSnapshot().positionIn() * TapeMachineEngine::kCellsPerInch;
    verify = true;
    run (3.0, true); // input silent: everything heard now comes off the tape
    float pk = 0.0f;
    for (float s : out[0]) pk = std::max (pk, std::abs (s));
    logState ("playing", e.transportSnapshot());
    std::printf ("[demo] playback from tape: track 1 line-out peak %.4f (recorded at %.4f), max |playback - original input| over %lld samples = %.3g\n",
                 pk, std::pow (10.0, -3.0 / 20.0), (long long) verifyCount, verifyErr);
    e.setGain (0, 0.0f);
    fillInput (true);
    e.processBlock (inPtr.data(), nIn, outPtr.data(), nOut, block);
    float silenced = 0.0f;
    for (float s : out[0]) silenced = std::max (silenced, std::abs (s));
    std::printf ("[demo] fader 1 at the bottom, track 1 line-out peak %.3g\n", silenced);
    e.setGain (0, 1.0f);
    std::printf ("[demo] dropped writes %llu, tape memory chunks in use %d\n", (unsigned long long) e.droppedWrites(), e.tapeChunksInUse());
}
} // namespace

class SantoyiApplication : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override    { return JUCE_APPLICATION_NAME_STRING; }
    const juce::String getApplicationVersion() override { return JUCE_APPLICATION_VERSION_STRING; }
    bool moreThanOneInstanceAllowed() override          { return true; }

    void initialise (const juce::String&) override
    {
        const auto args = getCommandLineParameterArray();
        const int snapIdx = args.indexOf ("--snapshot");
        if (snapIdx >= 0)
        {
            setApplicationReturnValue (snapshot (args[snapIdx + 1], args.contains ("--demo-play"), args.contains ("--demo-record")) ? 0 : 1);
            quit();
            return;
        }
        mainWindow = std::make_unique<MainWindow> (getApplicationName());
    }

    void shutdown() override { mainWindow = nullptr; }
    void systemRequestedQuit() override { quit(); }

    static bool snapshot (const juce::String& path, bool demoPlay, bool demoRecord)
    {
        if (path.isEmpty()) { std::fprintf (stderr, "--snapshot needs a file name\n"); return false; }
        MainComponent comp (false);
        comp.setSize (1360, 820);
        if (juce::JUCEApplication::getCommandLineParameterArray().contains ("--reel-10in"))
            comp.engine().loadReel (reel10in2500ft());
        if (demoPlay || demoRecord)
            runDemo (comp.engine(), demoRecord);
        comp.refresh (0.0);
        const auto img = comp.createComponentSnapshot (comp.getLocalBounds(), true, 1.0f);
        juce::File f = juce::File::getCurrentWorkingDirectory().getChildFile (path);
        f.deleteFile();
        juce::FileOutputStream os (f);
        juce::PNGImageFormat png;
        const bool ok = os.openedOk() && png.writeImageToStream (img, os);
        std::printf ("snapshot %s -> %s\n", ok ? "written" : "FAILED", f.getFullPathName().toRawUTF8());
        return ok;
    }

    class MainWindow : public juce::DocumentWindow
    {
    public:
        explicit MainWindow (const juce::String& name)
            : DocumentWindow (name, style::paper, DocumentWindow::allButtons)
        {
            setUsingNativeTitleBar (true);
            setContentOwned (new MainComponent (true), true);
            setResizable (true, true);
            setResizeLimits (1200, 740, 3000, 1800);
            centreWithSize (getWidth(), getHeight());
            setVisible (true);
        }
        void closeButtonPressed() override { JUCEApplication::getInstance()->systemRequestedQuit(); }
    private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainWindow)
    };

private:
    std::unique_ptr<MainWindow> mainWindow;
};

START_JUCE_APPLICATION (SantoyiApplication)
