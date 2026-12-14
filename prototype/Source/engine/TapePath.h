// Santoyi tape path. Our own curves, from the decided notes.
// Not a copied schematic and not a copied plugin.
//
// Record EQ lifts the highs. Play EQ puts them back (IEC, no bass corner).
// 35 µs at 15 ips. 30 ips uses half of that, 17.5 µs, the same step the notes
// already take from 70 µs at 7.5 ips to 35 µs at 15. A guard pole above the
// audio band keeps the lift stable. The two filters cancel when the tone is quiet.
//
// The play gap is 2.5 µm and the record gap is 4 µm. The first null sits far
// above hearing, so the top stays clear. Head bump is left flat (under 1 dB).
// Quiet samples stay straight: that is the light 15 ips overbias, with no
// 240 kHz tone in the audio rate. 30 ips bias is not numbered, so the bend
// does not change with speed. What does change is the lift and the gap.
//
// The input stage adds a little even harmonic. The play-head amp stays clean.
// The mix bus bends only once the sum gets loud. No hiss. No wear.
#pragma once

#include <algorithm>
#include <cmath>

namespace santoyi
{
namespace tape_detail
{
constexpr double kPi = 3.14159265358979323846;

inline float flush (float x) noexcept
{
    return std::abs (x) < 1.0e-15f ? 0.0f : x;
}

// Recorded program in, the aligned tone out. Linear below half scale.
inline float tapeCurve (float x) noexcept
{
    const float ax = std::abs (x);
    if (ax <= 0.5f)
        return x;
    const float sign = x < 0.0f ? -1.0f : 1.0f;
    const float over = ax - 0.5f;
    return sign * (0.5f + over / (1.0f + 2.0f * over));
}

// One track at a normal level passes. A loud sum eases off.
inline float sumCurve (float x) noexcept
{
    const float ax = std::abs (x);
    if (ax <= 0.85f)
        return x;
    const float sign = x < 0.0f ? -1.0f : 1.0f;
    const float over = ax - 0.85f;
    return sign * (0.85f + over / (1.0f + 2.0f * over));
}

struct DcBlock
{
    float c = 1.0f;
    float x1 = 0.0f;
    float y1 = 0.0f;

    void set (double sampleRate) noexcept
    {
        const double sr = sampleRate > 1.0 ? sampleRate : 48000.0;
        c = (float) std::exp (-2.0 * kPi * 2.0 / sr);
    }

    void reset() noexcept { x1 = y1 = 0.0f; }

    float process (float x) noexcept
    {
        const float y = flush (c * (y1 + x - x1));
        x1 = x;
        y1 = y;
        return y;
    }
};

struct Shelf
{
    float b0 = 1.0f, b1 = 0.0f, a1 = 0.0f;
    float x1 = 0.0f, y1 = 0.0f;

    void reset() noexcept { x1 = y1 = 0.0f; }

    // record == true lifts above 1/(2π·tau). The other setting is the inverse.
    void set (bool record, double tauSec, double sampleRate) noexcept
    {
        const double sr = sampleRate > 1.0 ? sampleRate : 48000.0;
        const double tau = tauSec > 1.0e-7 ? tauSec : 35.0e-6;
        const double wz = 1.0 / tau;
        const double fp = std::min (40000.0, 0.45 * sr);
        const double wp = 2.0 * kPi * fp;
        const double k = 2.0 * sr;
        if (record)
        {
            const double g = wp / wz;
            const double den = k + wp;
            b0 = (float) (g * (k + wz) / den);
            b1 = (float) (g * (wz - k) / den);
            a1 = (float) ((wp - k) / den);
        }
        else
        {
            const double g = wz / wp;
            const double den = k + wz;
            b0 = (float) (g * (k + wp) / den);
            b1 = (float) (g * (wp - k) / den);
            a1 = (float) ((wz - k) / den);
        }
    }

    float process (float x) noexcept
    {
        const float y = flush (b0 * x + b1 * x1 - a1 * y1);
        x1 = x;
        y1 = y;
        return y;
    }
};

struct GapLoss
{
    float a = 1.0f;
    float z = 0.0f;

    void reset() noexcept { z = 0.0f; }

    // Match the gap sinc at one high tone. Under ~0.03 dB, leave the sample alone.
    void set (double gapM, double ips, double sampleRate) noexcept
    {
        a = 1.0f;
        const double sr = sampleRate > 1.0 ? sampleRate : 48000.0;
        const double v = std::abs (ips) * 0.0254;
        const double f = std::min (18000.0, 0.40 * sr);
        if (! (v > 0.0) || ! (gapM > 0.0) || ! (f > 0.0))
            return;

        const double x = kPi * gapM * f / v;
        const double target = x < 1.0e-8 ? 1.0 : std::sin (x) / x;
        if (! (target > 0.0) || target > 0.997)
            return;

        const double w = 2.0 * kPi * f / sr;
        const double T = target * target;
        const double cosw = std::cos (w);
        const double A = 1.0 - T;
        const double B = 2.0 * (T * cosw - 1.0);
        const double disc = B * B - 4.0 * A * A;
        if (! (disc > 0.0) || ! (A > 0.0))
            return;
        const double root = std::sqrt (disc);
        const double r0 = (-B + root) / (2.0 * A);
        const double r1 = (-B - root) / (2.0 * A);
        const double b = (r0 > 0.0 && r0 < 1.0) ? r0 : r1;
        if (! (b > 0.0 && b < 1.0))
            return;
        a = (float) (1.0 - b);
    }

    float process (float x) noexcept
    {
        if (a >= 1.0f)
            return x;
        z = flush (z + a * (x - z));
        return z;
    }
};

struct Voice
{
    static constexpr double kPlayGapM = 2.5e-6;
    static constexpr double kRecordGapM = 4.0e-6;
    static constexpr float kPreamp = 0.03f;

    DcBlock dc;
    Shelf rec;
    Shelf play;
    GapLoss gapRec;
    GapLoss gapPlay;

    void prepare (double sampleRate) noexcept
    {
        dc.set (sampleRate);
        reset();
    }

    void reset() noexcept
    {
        dc.reset();
        rec.reset();
        play.reset();
        gapRec.reset();
        gapPlay.reset();
    }

    void update (double sampleRate, double ips) noexcept
    {
        const double speed = std::abs (ips);
        const double tau = speed >= 22.0 ? 17.5e-6 : 35.0e-6;
        rec.set (true, tau, sampleRate);
        play.set (false, tau, sampleRate);
        gapRec.set (kRecordGapM, speed > 0.0 ? speed : 15.0, sampleRate);
        gapPlay.set (kPlayGapM, speed > 0.0 ? speed : 15.0, sampleRate);
    }

    // Input monitor: the input stage only. The tape is not in this path.
    float monitor (float x) noexcept
    {
        return dc.process (x + kPreamp * x * x);
    }

    // Playback of stored tape. Storage itself stays the recorded samples.
    float playback (float x) noexcept
    {
        float y = dc.process (x + kPreamp * x * x);
        y = rec.process (y);
        y = gapRec.process (y);
        y = tapeCurve (y);
        y = gapPlay.process (y);
        y = play.process (y);
        return y;
    }
};

} // namespace tape_detail
} // namespace santoyi
