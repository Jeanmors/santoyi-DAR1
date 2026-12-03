#include "ui/MachineView.h"

#include <cmath>
#include <vector>

namespace santoyi
{

using juce::Point;

// ============================================================================
// Geometry helpers (deck coordinates are inches; origin = deck centre line,
// y = 0 on the reel centres, y grows downward like the screen).
// ============================================================================
namespace
{
    struct Wheel
    {
        Point<double> c;
        double r;
        int orient; // +1: tape wraps clockwise (on screen) while moving forward, -1: anticlockwise
    };

    double cross (Point<double> a, Point<double> b) { return a.x * b.y - a.y * b.x; }

    // Tangent segment for tape leaving wheel a and arriving on wheel b.
    // Enumerates the four common tangents and keeps the one whose travel
    // direction matches each wheel's wrap orientation.
    bool tangent (const Wheel& a, const Wheel& b, Point<double>& pa, Point<double>& pb)
    {
        const auto d = b.c - a.c;
        const double D = std::hypot (d.x, d.y);
        const double phi = std::atan2 (d.y, d.x);
        for (int s2 : { +1, -1 })
            for (int pm : { +1, -1 })
            {
                const double ra = a.r, rb = s2 * b.r;
                const double k = (ra - rb) / D;
                if (std::abs (k) > 1.0) continue;
                const double th = phi + pm * std::acos (k);
                const Point<double> n (std::cos (th), std::sin (th));
                const auto p1 = a.c + n * ra;
                const auto p2 = b.c + n * rb;
                const auto tv = p2 - p1;
                if ((cross (p1 - a.c, tv) > 0 ? 1 : -1) == a.orient
                    && (cross (p2 - b.c, tv) > 0 ? 1 : -1) == b.orient)
                {
                    pa = p1; pb = p2;
                    return true;
                }
            }
        return false;
    }

    // JUCE arc angle (0 = 12 o'clock, clockwise) of point p around c.
    float juceAngle (Point<double> c, Point<double> p) { return (float) std::atan2 (p.x - c.x, -(p.y - c.y)); }

    struct Mapper
    {
        Point<float> origin; float ppi;
        Point<float> operator() (Point<double> p) const { return { origin.x + (float) p.x * ppi, origin.y + (float) p.y * ppi }; }
        float len (double in) const { return (float) in * ppi; }
    };

    juce::String fmt (double v, int dp) { return juce::String (v, dp); }

    // Deck layout (inches)
    constexpr double kReelX = 13.5, kHeadLine = 9.2;
}

// ============================================================================
// DeckView
// ============================================================================
void DeckView::update (const TapeTransport& t, const std::array<bool, kTracks>& armed)
{
    t_ = t;
    armed_ = armed;
    repaint();
}

void DeckView::paint (juce::Graphics& g)
{
    using namespace style;
    const auto b = getLocalBounds().toFloat();
    g.setColour (ink);
    g.drawRect (b, 1.0f);

    // Scale: the deck is laid out on a 44 x 21 inch plate.
    const float ppi = juce::jmin (b.getWidth() / 44.0f, b.getHeight() / 21.0f);
    const Mapper m { { b.getCentreX(), b.getY() + (b.getHeight() - ppi * 21.0f) * 0.5f + ppi * 7.9f }, ppi };

    const ReelSpec& spec = t_.reel();
    const double flangeR = spec.flangeDiameterIn * 0.5;
    const double hubR = spec.hubRadiusIn();
    const double rSupply = t_.supplyRadiusIn();
    const double rTakeup = t_.takeupRadiusIn();
    const bool rolling = t_.state() == TransportState::Playing || t_.state() == TransportState::Recording;
    const bool recording = t_.state() == TransportState::Recording;

    // ---- construction lines: centre line, reel centre line, head line ----
    g.setColour (faint);
    {
        const float dash[] = { 6.0f, 4.0f };
        g.drawDashedLine ({ m ({ 0, -7.6 }), m ({ 0, 12.9 }) }, dash, 2, 0.6f);
        g.drawDashedLine ({ m ({ -21.5, 0 }), m ({ 21.5, 0 }) }, dash, 2, 0.6f);
        g.drawDashedLine ({ m ({ -21.5, kHeadLine }), m ({ 21.5, kHeadLine }) }, dash, 2, 0.6f);
    }

    // ---- reels ----
    auto drawReel = [&] (double cx, double pack, double angle, const char* title, double rpm)
    {
        const auto c = m ({ cx, 0 });
        g.setColour (fill);
        g.fillEllipse (juce::Rectangle<float> (m.len (pack * 2), m.len (pack * 2)).withCentre (c));
        g.setColour (ink);
        g.drawEllipse (juce::Rectangle<float> (m.len (flangeR * 2), m.len (flangeR * 2)).withCentre (c), 1.6f);
        g.drawEllipse (juce::Rectangle<float> (m.len (pack * 2), m.len (pack * 2)).withCentre (c), 1.0f);
        g.setColour (paper);
        g.fillEllipse (juce::Rectangle<float> (m.len (hubR * 2), m.len (hubR * 2)).withCentre (c));
        g.setColour (ink);
        g.drawEllipse (juce::Rectangle<float> (m.len (hubR * 2), m.len (hubR * 2)).withCentre (c), 1.0f);
        g.drawEllipse (juce::Rectangle<float> (m.len (1.2), m.len (1.2)).withCentre (c), 1.0f); // spindle

        // Three flange windows / spokes, rotating with the reel.
        for (int k = 0; k < 3; ++k)
        {
            const double a = angle + k * 2.0 * kPi / 3.0;
            const Point<double> dir (std::cos (a), std::sin (a));
            const auto p0 = Point<double> (cx, 0) + dir * 0.6;
            const auto p1 = Point<double> (cx, 0) + dir * hubR;
            g.drawLine ({ m (p0), m (p1) }, 1.4f);
            // window outline on the flange beyond the pack
            const double w0 = a - 0.32, w1 = a + 0.32;
            juce::Path win;
            const double ri = hubR + 0.35, ro = flangeR - 0.45;
            win.startNewSubPath (m ({ cx + ri * std::cos (w0), ri * std::sin (w0) }));
            win.lineTo (m ({ cx + ro * std::cos (w0), ro * std::sin (w0) }));
            win.addCentredArc (c.x, c.y, m.len (ro), m.len (ro), 0, (float) (w0 + kPi / 2), (float) (w1 + kPi / 2));
            win.lineTo (m ({ cx + ri * std::cos (w1), ri * std::sin (w1) }));
            win.addCentredArc (c.x, c.y, m.len (ri), m.len (ri), 0, (float) (w1 + kPi / 2), (float) (w0 + kPi / 2));
            win.closeSubPath();
            g.setColour (faint);
            g.strokePath (win, juce::PathStrokeType (0.8f));
            g.setColour (ink);
        }
        // index tick on the pack edge so rotation reads in a still frame
        {
            const Point<double> dir (std::cos (angle), std::sin (angle));
            g.drawLine ({ m (Point<double> (cx, 0) + dir * (pack - 0.5)), m (Point<double> (cx, 0) + dir * pack) }, 2.0f);
        }

        g.setFont (mono (12.0f));
        const auto label = m ({ cx - flangeR, -flangeR - 0.15 });
        g.drawText (juce::String (title) + "   pack " + fmt (pack * 2, 2) + " in dia   " + fmt (std::abs (rpm), 1) + " rpm",
                    juce::Rectangle<float> (label.x, label.y - 16, m.len (flangeR * 2), 16), juce::Justification::centred);
    };
    // Reel angle: positive tape motion turns both reels clockwise on screen.
    drawReel (-kReelX, rSupply, t_.supplyAngle(), "SUPPLY", t_.supplyRpm());
    drawReel (kReelX, rTakeup, t_.takeupAngle(), "TAKE-UP", t_.takeupRpm());

    // ---- tape path wheels ----
    const double tensionR = 0.65, guideR = 0.4, capR = 0.3, pinchR = 0.62;
    const Wheel supply { { -kReelX, 0 }, rSupply, +1 };
    const Wheel tensL { { -9.8, 7.6 }, tensionR, -1 };
    const Wheel guideL { { -6.4, kHeadLine - guideR }, guideR, -1 };
    const Wheel guideR_ { { 6.4, kHeadLine - guideR }, guideR, -1 };
    const Wheel tensR { { 9.8, 7.6 }, tensionR, -1 };
    const Wheel takeup { { kReelX, 0 }, rTakeup, +1 };

    std::vector<Wheel> path { supply, tensL, guideL, guideR_, tensR, takeup };
    std::vector<std::pair<Point<double>, Point<double>>> segs;
    for (size_t i = 0; i + 1 < path.size(); ++i)
    {
        Point<double> a, bb;
        if (tangent (path[i], path[i + 1], a, bb)) segs.push_back ({ a, bb });
    }

    // tension arms + pivots
    g.setColour (ink);
    for (auto [roller, pivot] : { std::pair { tensL.c, Point<double> (-11.8, 10.2) }, std::pair { tensR.c, Point<double> (11.8, 10.2) } })
    {
        g.drawLine ({ m (roller), m (pivot) }, 3.0f);
        g.fillEllipse (juce::Rectangle<float> (m.len (0.36), m.len (0.36)).withCentre (m (pivot)));
    }

    // tape: tangent segments + wraps around each roller
    if (segs.size() == path.size() - 1)
    {
        juce::Path tape;
        tape.startNewSubPath (m (segs[0].first));
        tape.lineTo (m (segs[0].second));
        for (size_t i = 1; i < segs.size(); ++i)
        {
            const auto& w = path[i];
            const float a0 = juceAngle (w.c, segs[i - 1].second);
            float a1 = juceAngle (w.c, segs[i].first);
            if (w.orient > 0) { while (a1 < a0) a1 += juce::MathConstants<float>::twoPi; }
            else              { while (a1 > a0) a1 -= juce::MathConstants<float>::twoPi; }
            const auto cc = m (w.c);
            tape.addCentredArc (cc.x, cc.y, m.len (w.r), m.len (w.r), 0, a0, a1, false);
            tape.lineTo (m (segs[i].second));
        }
        g.setColour (ink);
        g.strokePath (tape, juce::PathStrokeType (2.2f));
    }

    for (auto* w : { &tensL, &guideL, &guideR_, &tensR })
    {
        const auto cc = m (w->c);
        g.setColour (paper);
        g.fillEllipse (juce::Rectangle<float> (m.len (w->r * 2), m.len (w->r * 2)).withCentre (cc));
        g.setColour (ink);
        g.drawEllipse (juce::Rectangle<float> (m.len (w->r * 2), m.len (w->r * 2)).withCentre (cc), 1.2f);
        g.fillEllipse (juce::Rectangle<float> (m.len (0.14), m.len (0.14)).withCentre (cc));
    }

    // ---- head block: erase, record (sync), playback (repro) ----
    const double headW = 1.0, headH = 1.5;
    const double headX[] = { -4.0, -2.3, -0.6 };
    const char* headName[] = { "ERASE", "REC/SYNC", "REPRO" };
    const bool headActive[] = { recording, recording, rolling };
    {
        const auto tl = m ({ -5.0, kHeadLine + 0.25 });
        const auto br = m ({ 0.4, kHeadLine + headH + 0.55 });
        g.setColour (ink);
        g.drawRect (juce::Rectangle<float> (tl, br), 1.0f);  // head block plate
        g.setFont (mono (11.0f));
        g.drawText ("HEAD BLOCK", juce::Rectangle<float> (tl.x, br.y + 17, br.x - tl.x, 14), juce::Justification::centred);
    }
    for (int i = 0; i < 3; ++i)
    {
        const auto tl = m ({ headX[i] - headW / 2, kHeadLine });
        const auto r = juce::Rectangle<float> (tl.x, tl.y, m.len (headW), m.len (headH));
        g.setColour (headActive[i] ? fill : paper);
        g.fillRect (r);
        g.setColour (ink);
        g.drawRect (r, headActive[i] ? 2.0f : 1.0f);
        g.drawLine (r.getCentreX(), r.getY(), r.getCentreX(), r.getY() + m.len (0.35), 1.0f); // gap
        // name under the head block plate, with a leader line up to the head
        const float plateBottom = m ({ 0, kHeadLine + headH + 0.55 }).y;
        g.drawLine (r.getCentreX(), r.getBottom(), r.getCentreX(), plateBottom + 2, 0.6f);
        g.setFont (mono (10.5f));
        g.drawText (headName[i], juce::Rectangle<float> (m.len (1.7), 14.0f).withCentre ({ r.getCentreX(), plateBottom + 9 }),
                    juce::Justification::centred);
    }

    // ---- capstan + pinch roller ----
    {
        const Point<double> capC (2.2, kHeadLine + capR);
        g.setColour (ink);
        g.drawEllipse (juce::Rectangle<float> (m.len (capR * 2), m.len (capR * 2)).withCentre (m (capC)), 1.4f);
        g.fillEllipse (juce::Rectangle<float> (m.len (0.12), m.len (0.12)).withCentre (m (capC)));
        g.drawEllipse (juce::Rectangle<float> (m.len (1.6), m.len (1.6)).withCentre (m (capC)), 0.6f); // motor flange
        const double lift = rolling ? 0.0 : 0.45;
        const Point<double> pinC (2.2, kHeadLine - pinchR - lift);
        const auto pr = juce::Rectangle<float> (m.len (pinchR * 2), m.len (pinchR * 2)).withCentre (m (pinC));
        g.setColour (paper); g.fillEllipse (pr);
        g.setColour (ink);   g.drawEllipse (pr, 1.4f);
        g.drawLine ({ m (pinC), m ({ 3.9, kHeadLine - 2.2 }) }, 2.0f); // pinch arm
        g.fillEllipse (juce::Rectangle<float> (m.len (0.3), m.len (0.3)).withCentre (m ({ 3.9, kHeadLine - 2.2 })));
        g.setFont (mono (10.5f));
        g.drawText ("CAPSTAN / PINCH", juce::Rectangle<float> (m.len (3.8), 14.0f).withCentre (m ({ 2.2, kHeadLine + 1.15 })),
                    juce::Justification::centred);
    }

    // ---- head stack (end view): 16 tracks across 2.000 in of tape ----
    {
        const double x0 = -21.5, y0 = 9.2, w = 6.6, h = 3.6;
        auto box = juce::Rectangle<float> (m ({ x0, y0 }), m ({ x0 + w, y0 + h }));
        g.setColour (ink);
        g.drawRect (box, 1.0f);
        g.setFont (mono (10.5f));
        g.drawText ("HEAD STACK  16 TR / 2.000 IN", box.removeFromTop (16).reduced (4, 0), juce::Justification::centredLeft);
        // tape cross-section, drawn 2 in wide
        const double tx0 = x0 + 0.3, tw = w - 0.6, tapeIn = spec.tapeWidthIn;
        const double trackW = 0.070, edge = 0.035;
        const double pitch = (tapeIn - 2 * edge - trackW) / 15.0;
        const double sc = tw / tapeIn;
        const double ty = y0 + 1.1, th = 1.9;
        g.drawRect (juce::Rectangle<float> (m ({ tx0, ty }), m ({ tx0 + tw, ty + th })), 1.0f);
        for (int k = 0; k < kTracks; ++k)
        {
            const double tx = tx0 + (edge + k * pitch) * sc;
            const auto r = juce::Rectangle<float> (m ({ tx, ty + 0.2 }), m ({ tx + trackW * sc, ty + th - 0.5 }));
            if (armed_[(size_t) k]) g.fillRect (r); else g.drawRect (r, 0.8f);
            if (k % 3 == 0 || k == 15)
                g.drawText (juce::String (k + 1), juce::Rectangle<float> (r.getCentreX() - 10, r.getBottom() + 1, 20, 12), juce::Justification::centred);
        }
    }

    // ---- engineering readout ----
    {
        juce::StringArray lines;
        lines.add ("TAPE    " + fmt (spec.tapeWidthIn, 3) + " in x " + juce::String ((int) spec.tapeLengthFt) + " ft, "
                   + fmt (spec.tapeThicknessIn * 1000.0, 2) + " mil");
        lines.add ("REEL    " + juce::String (spec.name) + ", hub " + fmt (spec.hubDiameterIn, 1) + " in");
        lines.add ("SPEED   " + juce::String ((int) t_.speedIps()) + " ips   v = " + fmt (t_.velocityIps(), 1) + " in/s");
        lines.add ("SUPPLY  r = " + fmt (rSupply, 3) + " in   w = " + fmt (std::abs (t_.supplyRpm()), 1) + " rpm");
        lines.add ("TAKEUP  r = " + fmt (rTakeup, 3) + " in   w = " + fmt (std::abs (t_.takeupRpm()), 1) + " rpm");
        lines.add ("w = v / r,   r = sqrt(r_hub^2 + L*t/pi)");
        const auto tl = m ({ 13.6, 9.2 });
        g.setColour (ink);
        g.setFont (mono (11.5f));
        for (int i = 0; i < lines.size(); ++i)
            g.drawText (lines[i], juce::Rectangle<float> (tl.x, tl.y + i * 15.0f, b.getRight() - tl.x - 6, 15), juce::Justification::centredLeft);
    }

    // scale bar: 1 ft
    {
        const auto p0 = m ({ -6.0, -7.3 });
        g.setColour (ink);
        g.drawLine (p0.x, p0.y, p0.x + m.len (12.0), p0.y, 1.0f);
        g.drawLine (p0.x, p0.y - 4, p0.x, p0.y + 4, 1.0f);
        g.drawLine (p0.x + m.len (12.0), p0.y - 4, p0.x + m.len (12.0), p0.y + 4, 1.0f);
        g.setFont (mono (10.5f));
        g.drawText ("12 in (drawn to scale)", juce::Rectangle<float> (p0.x, p0.y + 2, m.len (12.0), 14), juce::Justification::centred);
    }
}

// ============================================================================
// MeterBridge
// ============================================================================
void MeterBridge::update (const std::array<float, kTracks>& levels, const std::array<bool, kTracks>& armed, bool recording)
{
    levels_ = levels;
    armed_ = armed;
    recording_ = recording;
    repaint();
}

juce::Rectangle<float> MeterBridge::meterRect (int track) const
{
    const auto area = getLocalBounds().toFloat().withTrimmedLeft (56).withTrimmedRight (8);
    const float cellW = area.getWidth() / kTracks;
    const float x = area.getX() + cellW * track;
    return { x + cellW * 0.32f, area.getY() + 26.0f, cellW * 0.36f, area.getHeight() - 26.0f - 40.0f };
}

juce::Rectangle<int> MeterBridge::armKeyBounds (int track) const
{
    const auto area = getLocalBounds().toFloat().withTrimmedLeft (56).withTrimmedRight (8);
    const float cellW = area.getWidth() / kTracks;
    const float x = area.getX() + cellW * track;
    return juce::Rectangle<float> (x + cellW * 0.15f, area.getBottom() - 32.0f, cellW * 0.7f, 26.0f).toNearestInt();
}

void MeterBridge::paint (juce::Graphics& g)
{
    using namespace style;
    const auto b = getLocalBounds().toFloat();
    g.setColour (ink);
    g.drawRect (b, 1.0f);
    g.setFont (mono (11.0f));
    g.drawText ("dBFS", juce::Rectangle<float> (4, 6, 48, 14), juce::Justification::centredLeft);

    auto yFor = [this] (const juce::Rectangle<float>& r, float db)
    {
        const float n = juce::jlimit (0.0f, 1.0f, (db - kMinDb) / (kMaxDb - kMinDb));
        return r.getBottom() - n * r.getHeight();
    };

    const float ticks[] = { 6, 0, -6, -12, -18, -24, -36, -48 };
    const auto r0 = meterRect (0);
    for (float db : ticks)
    {
        const float y = yFor (r0, db);
        g.setColour (faint);
        g.drawHorizontalLine ((int) y, 50.0f, b.getRight() - 8.0f);
        g.setColour (ink);
        g.drawText (juce::String ((int) db), juce::Rectangle<float> (4, y - 7, 40, 14), juce::Justification::centredRight);
    }

    for (int t = 0; t < kTracks; ++t)
    {
        const auto r = meterRect (t);
        g.setColour (paper);
        g.fillRect (r);
        const float lv = levels_[(size_t) t];
        if (lv > 0.0f)
        {
            const float db = juce::jmax (kMinDb, 20.0f * std::log10 (lv));
            const float y = yFor (r, db);
            g.setColour (ink);
            g.fillRect (r.withTop (y));
        }
        g.setColour (ink);
        g.drawRect (r, 1.0f);
        g.drawHorizontalLine ((int) yFor (r, 0.0f), r.getX() - 3, r.getRight() + 3); // 0 dBFS mark
        g.setFont (mono (13.0f, true));
        g.drawText (juce::String (t + 1), juce::Rectangle<float> (r.getCentreX() - 20, 4, 40, 18), juce::Justification::centred);
    }
}

// ============================================================================
// CounterView
// ============================================================================
void CounterView::update (const TapeTransport& t, const juce::String& message)
{
    t_ = t;
    message_ = message;
    repaint();
}

void CounterView::paint (juce::Graphics& g)
{
    using namespace style;
    auto b = getLocalBounds().toFloat();
    g.setColour (ink);
    g.drawRect (b, 1.0f);

    const double secs = t_.counterSeconds();
    const int total = (int) std::floor (secs);
    const int tenths = (int) std::floor ((secs - total) * 10.0);
    const auto time = juce::String::formatted ("%02d:%02d:%02d.%d", total / 3600, (total / 60) % 60, total % 60, tenths);

    auto inner = b.reduced (8, 4);
    auto digits = inner.removeFromLeft (inner.getWidth() * 0.5f);
    g.setFont (mono (juce::jmin (40.0f, digits.getHeight() * 0.62f), true));
    g.drawText (time, digits, juce::Justification::centredLeft);

    const double remain = (t_.tapeLengthIn() - t_.positionIn()) / t_.speedIps();
    g.setFont (mono (12.0f));
    juce::StringArray lines;
    lines.add (juce::String (toString (t_.state())) + "   " + juce::String ((int) t_.speedIps()) + " IPS");
    lines.add (fmt (t_.positionIn() / 12.0, 1) + " ft of " + juce::String ((int) t_.reel().tapeLengthFt)
               + " ft   remaining " + juce::String::formatted ("%02d:%02d", (int) remain / 60, (int) remain % 60));
    lines.add (message_);
    const float lh = inner.getHeight() / 3.0f;
    for (int i = 0; i < 3; ++i)
        g.drawText (lines[i], inner.withY (inner.getY() + i * lh).withHeight (lh), juce::Justification::centredLeft);
}

} // namespace santoyi
