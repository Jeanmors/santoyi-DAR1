// Santoyi DAR — core model tests: transport state machine, reel physics,
// tape store. Plain C++, no framework. Prints a log; exits non-zero on failure.
#include "core/TapeStore.h"
#include "core/TapeTransport.h"

#include <cmath>
#include <cstdio>
#include <vector>

using namespace santoyi;

static int failures = 0;
#define CHECK(cond) do { if (!(cond)) { ++failures; std::printf ("  FAIL  %s  (line %d)\n", #cond, __LINE__); } \
                         else std::printf ("  ok    %s\n", #cond); } while (0)

static void testStateMachine()
{
    std::printf ("\n== Transport state machine ==\n");
    TapeTransport t (reel10in2500ft());
    CHECK (t.state() == TransportState::Stopped);

    std::printf ("  record with 0 armed tracks -> %s\n", toString (t.record (0)));
    CHECK (t.record (0) == CommandResult::RejectedNoArmedTrack);
    CHECK (t.state() == TransportState::Stopped);

    CHECK (t.record (1) == CommandResult::Ok);
    CHECK (t.state() == TransportState::Recording);
    t.advance (2.0);
    std::printf ("  after 2 s RECORD at 30 ips: position = %.3f in\n", t.positionIn());
    CHECK (std::abs (t.positionIn() - 60.0) < 1e-9);

    t.armedTrackCountChanged (0);
    CHECK (t.state() == TransportState::Playing); // punch-out on disarm

    CHECK (t.record (3) == CommandResult::Ok);    // punch-in from play
    CHECK (t.play() == CommandResult::Ok);        // punch-out via PLAY
    CHECK (t.state() == TransportState::Playing);

    CHECK (t.setSpeed (TapeSpeed::Ips15) == CommandResult::RejectedSpeedWhileMoving);

    CHECK (t.fastForward() == CommandResult::Ok);
    std::printf ("  record during FF -> %s\n", toString (t.record (4)));
    CHECK (t.record (4) == CommandResult::RejectedWhileWinding);
    t.advance (0.5);
    std::printf ("  FF from PLAY (30 ips) after 0.5 s: v = %.1f ips (ramping to %.0f)\n", t.velocityIps(), TapeTransport::kWindSpeedIps);
    CHECK (std::abs (t.velocityIps() - (30.0 + 0.5 * TapeTransport::kWindAccelIpss)) < 1e-9);
    t.advance (5.0);
    CHECK (std::abs (t.velocityIps() - TapeTransport::kWindSpeedIps) < 1e-9);

    CHECK (t.rewind() == CommandResult::Ok);
    for (int i = 0; i < 100000 && t.state() == TransportState::Rewinding; ++i)
        t.advance (0.01);
    std::printf ("  rewind runs to head of tape and stops: state=%s pos=%.3f\n", toString (t.state()), t.positionIn());
    CHECK (t.state() == TransportState::Stopped);
    CHECK (t.positionIn() == 0.0);

    CHECK (t.setSpeed (TapeSpeed::Ips15) == CommandResult::Ok);
    CHECK (t.play() == CommandResult::Ok);
    t.advance (4.0);
    CHECK (std::abs (t.positionIn() - 60.0) < 1e-9);
    CHECK (std::abs (t.counterSeconds() - 4.0) < 1e-9);
    CHECK (t.stop() == CommandResult::Ok);
    CHECK (t.velocityIps() == 0.0);

    // Run off the tail of the tape: transport stops itself.
    CHECK (t.setSpeed (TapeSpeed::Ips30) == CommandResult::Ok);
    CHECK (t.play() == CommandResult::Ok);
    for (int i = 0; i < 2000 && t.state() == TransportState::Playing; ++i)
        t.advance (1.0);
    std::printf ("  play to tail: state=%s pos=%.1f in (length %.1f in)\n", toString (t.state()), t.positionIn(), t.tapeLengthIn());
    CHECK (t.state() == TransportState::Stopped);
    CHECK (t.positionIn() == t.tapeLengthIn());
    CHECK (t.play() == CommandResult::RejectedAtEndOfTape);
}

static void reelTable (const ReelSpec& s, double ips)
{
    std::printf ("\n== Reel physics: %s, 2-inch tape, %.4f in thick, hub %.2f in, %.0f ips ==\n",
                 s.name, s.tapeThicknessIn, s.hubDiameterIn, ips);
    std::printf ("  run time %.1f s (%.2f min)\n", s.tapeLengthIn() / ips, s.tapeLengthIn() / ips / 60.0);
    std::printf ("  %-8s %10s | %10s %10s | %10s %10s\n", "point", "pos(ft)", "supply D", "supply rpm", "takeup D", "takeup rpm");
    const char* names[] = { "start", "middle", "end" };
    const double fr[] = { 0.0, 0.5, 1.0 };
    for (int i = 0; i < 3; ++i)
    {
        const double x = fr[i] * s.tapeLengthIn();
        const double rs = packRadiusIn (s, s.tapeLengthIn() - x);
        const double rt = packRadiusIn (s, x);
        std::printf ("  %-8s %10.0f | %8.2f in %10.1f | %8.2f in %10.1f\n", names[i], x / 12.0,
                     2 * rs, radPerSecToRpm (angularVelocity (ips, rs)),
                     2 * rt, radPerSecToRpm (angularVelocity (ips, rt)));
    }
}

static void testPhysics()
{
    reelTable (reel10in2500ft(), 30.0);
    reelTable (reel10in2500ft(), 15.0);
    reelTable (reel14in5000ft(), 30.0);

    std::printf ("\n== Physics checks ==\n");
    const auto s = reel10in2500ft();
    const double full = packRadiusIn (s, s.tapeLengthIn());
    CHECK (full * 2 < s.flangeDiameterIn);           // the tape fits on the reel
    const auto s14 = reel14in5000ft();
    CHECK (packRadiusIn (s14, s14.tapeLengthIn()) * 2 < s14.flangeDiameterIn);
    // Conservation: pack area grows exactly by L*t.
    const double area = kPi * (full * full - s.hubRadiusIn() * s.hubRadiusIn());
    CHECK (std::abs (area - s.tapeLengthIn() * s.tapeThicknessIn) < 1e-9);
    // Integrated reel angle == integral of v/R(x) dx/v. Check supply angle
    // against a fine numeric integral over a full play.
    TapeTransport t (s);
    t.play();
    for (int i = 0; i < 1000 && t.state() == TransportState::Playing; ++i)
        t.advance (1.0);
    double ref = 0.0; const int N = 200000;
    for (int i = 0; i < N; ++i)
    {
        const double x = (i + 0.5) / N * s.tapeLengthIn();
        ref += (s.tapeLengthIn() / N) / packRadiusIn (s, s.tapeLengthIn() - x);
    }
    std::printf ("  supply reel turns over whole reel: model %.2f, numeric %.2f\n", t.supplyAngle() / (2 * kPi), ref / (2 * kPi));
    CHECK (std::abs (t.supplyAngle() - ref) / ref < 1e-4);
    CHECK (std::abs (t.supplyAngle() - t.takeupAngle()) / ref < 1e-4); // both reels turn the same total
}

static void testTapeStore()
{
    std::printf ("\n== Tape store (in-memory 16-track tape) ==\n");
    TapeStore tape (16, 3200LL * 600, 4096, 256); // 600 in of tape at 3200 cells/in
    tape.refillPool (64);

    CHECK (tape.readCell (3, 12345) == 0.0f); // virgin tape is silent

    // Record at "15 ips" (1 cell per sample): bit-exact round trip.
    std::vector<float> in (10000);
    for (size_t i = 0; i < in.size(); ++i) in[i] = (float) std::sin (0.01 * (double) i) * 0.5f;
    double pos = 1000.0; float prev = 0.0f;
    for (size_t i = 0; i < in.size(); ++i) { tape.writeSpan (2, pos, prev, pos + 1.0, in[i]); prev = in[i]; pos += 1.0; }
    bool exact = true;
    for (size_t i = 0; i < in.size(); ++i) exact &= tape.readAt (2, 1001.0 + (double) i) == in[i];
    CHECK (exact);
    CHECK (tape.readCell (1, 1500) == 0.0f); // other tracks untouched

    // Re-record (overwrite) part of it: no undo, old take is gone.
    pos = 2000.0; prev = tape.readCell (2, 2000);
    for (int i = 0; i < 100; ++i) { tape.writeSpan (2, pos, prev, pos + 1.0, 0.25f); prev = 0.25f; pos += 1.0; }
    CHECK (tape.readCell (2, 2050) == 0.25f);

    // Record at "30 ips" (2 cells per sample), play back at 30: exact.
    pos = 200000.0; prev = 0.0f;
    for (size_t i = 0; i < in.size(); ++i) { tape.writeSpan (5, pos, prev, pos + 2.0, in[i]); prev = in[i]; pos += 2.0; }
    exact = true;
    for (size_t i = 0; i < in.size(); ++i) exact &= tape.readAt (5, 200002.0 + 2.0 * (double) i) == in[i];
    CHECK (exact);
    // ...played back at "15 ips" it is twice as long (half speed, an octave down).
    // At 15 ips the head moves 1 cell per output sample, so output sample 2000
    // lands on cell 200002+2000 = the input sample 1000.
    std::printf ("  30-ips take read at 15 ips: output sample 2000 = %.6f, original input sample 1000 = %.6f\n",
                 tape.readAt (5, 200002.0 + 2000.0), in[1000]);
    CHECK (tape.readAt (5, 200002.0 + 2000.0) == in[1000]);
    CHECK (std::abs (tape.readAt (5, 200002.0 + 2.0 * 999) - in[999]) < 1e-7);
    std::printf ("  chunks in use: %d, dropped writes: %llu\n", tape.chunksInUse(), (unsigned long long) tape.droppedWrites());
    CHECK (tape.droppedWrites() == 0);
}

int main()
{
    testStateMachine();
    testPhysics();
    testTapeStore();
    std::printf ("\n%s (%d failure%s)\n", failures == 0 ? "ALL TESTS PASSED" : "TESTS FAILED", failures, failures == 1 ? "" : "s");
    return failures == 0 ? 0 : 1;
}
