#pragma once

// Pitch-preserving stretch between markers, written here.
// Not the licensed elastique engine.

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace santoyi
{

struct Transient
{
    int cell = 0;
    float strength = 0.0f;
};

namespace stretch_detail
{

inline constexpr double kPi = 3.141592653589793;

inline double acFrac (const std::vector<double>& ac, double lag)
{
    if (! (lag > 1.0) || ac.size() < 3)
        return 0.0;
    const int last = (int) ac.size() - 1;
    const int l0 = (int) std::floor (lag);
    if (l0 < 1)
        return 0.0;
    if (l0 >= last)
        return l0 == last ? ac[(size_t) last] : 0.0;
    const double f = lag - (double) l0;
    if (f < 1.0e-6)
        return ac[(size_t) l0];
    return ac[(size_t) l0] * (1.0 - f) + ac[(size_t) (l0 + 1)] * f;
}

inline double tempoScore (const std::vector<double>& ac, double hopSec, int bpm)
{
    if (bpm < 40 || ! (hopSec > 0.0))
        return 0.0;
    const double lag = (60.0 / (double) bpm) / hopSec;
    double s = acFrac (ac, lag);
    s += 0.25 * (acFrac (ac, lag - 1.0) + acFrac (ac, lag + 1.0));
    s += 0.15 * acFrac (ac, lag * 2.0);
    return s;
}

inline void linearResample (const float* in, int inN, float* out, int outN)
{
    if (inN <= 1)
    {
        const float s = inN == 1 ? in[0] : 0.0f;
        for (int i = 0; i < outN; ++i)
            out[i] = s;
        return;
    }
    if (outN == 1)
    {
        out[0] = in[0];
        return;
    }
    for (int i = 0; i < outN; ++i)
    {
        const double x = (double) i * (double) (inN - 1) / (double) (outN - 1);
        const int i0 = (int) x;
        if (i0 >= inN - 1)
        {
            out[i] = in[inN - 1];
            continue;
        }
        const float f = (float) (x - (double) i0);
        out[i] = in[i0] * (1.0f - f) + in[i0 + 1] * f;
    }
}

} // namespace stretch_detail

// 0 when the clip is under about 2 s, or when no tempo stands out.
inline int detectBpm (const float* samples, int n, double cellRate)
{
    if (samples == nullptr || n < 8 || ! (cellRate > 0.0))
        return 0;
    if ((double) n / cellRate < 2.0)
        return 0;

    const double hopSec = 0.010;
    const int hop = std::max (1, (int) std::lround (cellRate * hopSec));
    const int frames = n / hop;
    if (frames < 8)
        return 0;

    std::vector<float> onset ((size_t) frames, 0.0f);
    float prev = 0.0f;
    for (int i = 0; i < frames; ++i)
    {
        const int a = i * hop;
        const int b = std::min (n, a + hop);
        float m = 0.0f;
        for (int k = a; k < b; ++k)
            m = std::max (m, std::abs (samples[k]));
        onset[(size_t) i] = std::max (0.0f, m - prev);
        prev = m;
    }

    double mean = 0.0;
    for (float v : onset)
        mean += v;
    mean /= (double) frames;
    for (float& v : onset)
        v = (float) ((double) v - mean);

    // One pass over the lags the search can ask for. 40 BPM is a 1.5 s period,
    // and the score also looks one octave down from that.
    const int maxLag = std::min (frames - 2, (int) std::lround (3.2 / hopSec));
    if (maxLag < 4)
        return 0;

    std::vector<double> prefix ((size_t) frames + 1, 0.0);
    for (int i = 0; i < frames; ++i)
        prefix[(size_t) (i + 1)] = prefix[(size_t) i] + (double) onset[(size_t) i] * (double) onset[(size_t) i];

    std::vector<double> ac ((size_t) maxLag + 1, 0.0);
    for (int lag = 1; lag <= maxLag; ++lag)
    {
        const int len = frames - lag;
        double num = 0.0;
        for (int i = 0; i < len; ++i)
            num += (double) onset[(size_t) i] * (double) onset[(size_t) (i + lag)];
        const double e0 = prefix[(size_t) len];
        const double e1 = prefix[(size_t) frames] - prefix[(size_t) lag];
        if (e0 > 1.0e-12 && e1 > 1.0e-12)
            ac[(size_t) lag] = num / std::sqrt (e0 * e1);
    }

    int best = 120;
    double bestScore = -1.0;
    for (int bpm = 70; bpm <= 180; ++bpm)
    {
        const double s = stretch_detail::tempoScore (ac, hopSec, bpm);
        if (s > bestScore)
        {
            bestScore = s;
            best = bpm;
        }
    }
    if (! (bestScore >= 0.15))
        return 0;

    int choice = best;
    double choiceScore = bestScore;
    const int alts[2] = { best / 2, best * 2 };
    for (int alt : alts)
    {
        if (alt < 40 || alt > 240 || alt == best)
            continue;
        const double s = stretch_detail::tempoScore (ac, hopSec, alt);
        if (s > bestScore * 1.15 && s > choiceScore)
        {
            choice = alt;
            choiceScore = s;
        }
    }
    return choice;
}

// Local peaks in a 5 ms onset envelope. minGapSec drops the weaker of two close hits.
inline void detectTransients (const float* samples, int n, double cellRate,
                              double minGapSec, std::vector<Transient>& out)
{
    out.clear();
    if (samples == nullptr || n < 64 || ! (cellRate > 0.0))
        return;

    const double hopSec = 0.005;
    const int hop = std::max (1, (int) std::lround (cellRate * hopSec));
    const int frames = n / hop;
    if (frames < 3)
        return;

    std::vector<float> onset ((size_t) frames, 0.0f);
    float prev = 0.0f;
    float peak = 0.0f;
    for (int i = 0; i < frames; ++i)
    {
        const int a = i * hop;
        const int b = std::min (n, a + hop);
        float m = 0.0f;
        for (int k = a; k < b; ++k)
            m = std::max (m, std::abs (samples[k]));
        const float d = std::max (0.0f, m - prev);
        onset[(size_t) i] = d;
        prev = m;
        peak = std::max (peak, d);
    }
    if (peak < 1.0e-6f)
        return;

    const float floor = peak * 0.08f;
    const int rad = std::max (2, (int) std::lround (0.050 / hopSec));
    const int minGap = std::max (1, (int) std::lround (std::max (0.0, minGapSec) / hopSec));

    struct Hit
    {
        int frame = 0;
        float strength = 0.0f;
    };
    std::vector<Hit> hits;
    hits.reserve ((size_t) frames / 8);

    for (int i = 1; i < frames - 1; ++i)
    {
        const float s = onset[(size_t) i];
        if (s < floor)
            continue;
        if (! (s >= onset[(size_t) (i - 1)] && s > onset[(size_t) (i + 1)]))
            continue;

        double sum = 0.0;
        int cnt = 0;
        const int a = std::max (0, i - rad);
        const int b = std::min (frames - 1, i + rad);
        for (int k = a; k <= b; ++k)
        {
            if (k == i)
                continue;
            sum += onset[(size_t) k];
            ++cnt;
        }
        const float mean = cnt > 0 ? (float) (sum / (double) cnt) : 0.0f;
        if (s < mean * 2.5f)
            continue;
        hits.push_back ({ i, s });
    }

    std::vector<Hit> kept;
    kept.reserve (hits.size());
    for (const auto& h : hits)
    {
        if (! kept.empty() && h.frame - kept.back().frame < minGap)
        {
            if (h.strength > kept.back().strength)
                kept.back() = h;
            continue;
        }
        kept.push_back (h);
    }
    for (size_t i = 1; i < kept.size();)
    {
        if (kept[i].frame - kept[i - 1].frame < minGap)
        {
            if (kept[i].strength > kept[i - 1].strength)
                kept[i - 1] = kept[i];
            kept.erase (kept.begin() + (std::ptrdiff_t) i);
            continue;
        }
        ++i;
    }

    out.reserve (kept.size());
    for (const auto& h : kept)
    {
        const int cell = std::min (n - 1, h.frame * hop + hop / 2);
        out.push_back ({ cell, h.strength });
    }
}

// Pitch stays put. Equal lengths are copied. Very short pieces are linear.
// Otherwise waveform-similarity overlap-add, locked to the segment ends.
inline void stretchSegment (const float* in, int inN, float* out, int outN)
{
    if (in == nullptr || out == nullptr || inN <= 0 || outN <= 0)
        return;
    if (inN == outN)
    {
        std::copy (in, in + inN, out);
        return;
    }
    if (inN < 64 || outN < 64
        || std::abs ((double) inN / (double) outN - 1.0) < 0.001)
    {
        stretch_detail::linearResample (in, inN, out, outN);
        return;
    }

    const int W = std::min (1024, std::min (inN, outN));
    const int Hs = std::max (1, W / 4);
    const double Ha = (double) Hs * (double) inN / (double) outN;
    const int radius = std::min (Hs, 256);

    std::vector<float> win ((size_t) W);
    for (int i = 0; i < W; ++i)
    {
        const double phase = stretch_detail::kPi * 2.0 * ((double) i + 0.5) / (double) W;
        win[(size_t) i] = (float) (0.5 - 0.5 * std::cos (phase));
    }

    std::vector<float> acc ((size_t) outN, 0.0f);
    std::vector<float> wsum ((size_t) outN, 0.0f);

    const int guardMax = outN / Hs + 4;
    int k = 0;
    while (k * Hs < outN && k < guardMax)
    {
        const int syn = k * Hs;
        int center = (int) std::llround ((double) k * Ha);
        center = std::clamp (center, 0, inN - W);
        int best = center;

        if (k > 0)
        {
            double bestCorr = -1.0e300;
            const int overlap = 64;
            auto consider = [&] (int p)
            {
                p = std::clamp (p, 0, inN - W);
                double c = 0.0;
                int used = 0;
                for (int i = 0; i < overlap; ++i)
                {
                    const int oi = syn + i;
                    if (oi >= outN)
                        break;
                    if (wsum[(size_t) oi] < 1.0e-8f)
                        continue;
                    c += (double) in[p + i] * ((double) acc[(size_t) oi] / (double) wsum[(size_t) oi]);
                    ++used;
                }
                if (used > 0 && c > bestCorr)
                {
                    bestCorr = c;
                    best = p;
                }
            };

            for (int d = -radius; d <= radius; d += 8)
                consider (center + d);
            const int fine = best;
            for (int d = -8; d <= 8; ++d)
                consider (fine + d);
            best = std::clamp (best, 0, inN - W);
        }

        for (int i = 0; i < W; ++i)
        {
            const int oi = syn + i;
            if (oi >= outN)
                break;
            acc[(size_t) oi] += in[best + i] * win[(size_t) i];
            wsum[(size_t) oi] += win[(size_t) i];
        }
        ++k;
    }

    for (int i = 0; i < outN; ++i)
    {
        if (wsum[(size_t) i] > 1.0e-8f)
            out[i] = acc[(size_t) i] / wsum[(size_t) i];
        else
            out[i] = 0.0f;
    }
}

} // namespace santoyi
