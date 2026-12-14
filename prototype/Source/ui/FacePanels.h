// Page 1 of the drawing list, drawn as boxes and words.
// The mixer bars are the level of each channel. The fader scale is marked in dB.
// The library lists folders, audio files, and the words VST, EQ, FX, and OPTIONS.
// SANTOYI SF-1A is the only device. Its knobs are blank until Luis draws them.
#pragma once

#include "ui/PanelKey.h"
#include "ui/TimeStretch.h"

#include <juce_audio_formats/juce_audio_formats.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <memory>
#include <vector>

namespace santoyi
{

class SessionStrip : public juce::Component
{
public:
    std::function<void (juce::String)> onMessage;
    std::function<void()> onDegradeChanged;

    SessionStrip()
    {
        const char* names[] = { "CASS", "1/8", "1/4", "1/2", "1 IN", "2 IN" };
        for (int i = 0; i < 6; ++i)
        {
            sizeKeys_[(size_t) i] = std::make_unique<PanelKey> (names[i]);
            addAndMakeVisible (sizeKeys_[(size_t) i].get());
            sizeKeys_[(size_t) i]->onPress = [this, i] { setSizeIndex (i); };
        }
        addAndMakeVisible (degradeKey_);
        addAndMakeVisible (infoKey_);
        addAndMakeVisible (reloadKey_);
        degradeKey_.onPress = [this] { setDegrade (! degrade_); if (onDegradeChanged) onDegradeChanged(); };
        infoKey_.onPress = [this] { tell (infoText()); };
        reloadKey_.onPress = [this]
        {
            uses_ = 0;
            tell ("Fresh tape. The usage count is back to 0.");
            repaint();
        };
        setSizeIndex (5);
        setDegrade (false);
    }

    bool degradeOn() const noexcept { return degrade_; }
    int uses() const noexcept { return uses_; }

    void setDegrade (bool on)
    {
        degrade_ = on;
        degradeKey_.setLit (on);
        degradeKey_.setLabel (on ? "DEGRADATION: ON" : "DEGRADATION: OFF");
        repaint();
    }

    void countOneRecording()
    {
        ++uses_;
        if (degrade_ && uses_ == 15)
            tell ("15 recordings. Tape quality is low. Reload gives a fresh tape.");
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (style::ink);
        g.drawRect (getLocalBounds().toFloat(), 1.0f);

        g.setFont (style::mono (12.0f, true));
        g.drawText ("TAPE SIZE", 10, sizeKeys_[0]->getY(), 78, sizeKeys_[0]->getHeight(), juce::Justification::centredLeft);
        g.drawText ("PITCH", 10, knobArea_.getY(), 78, knobArea_.getHeight(), juce::Justification::centredLeft);

        g.setColour (style::ink);
        g.drawEllipse (knobArea_.toFloat().reduced (2.0f), 1.0f);
        const float limit = (float) maxPitch();
        const float ang = juce::degreesToRadians (-140.0f + 280.0f * ((pitch_ / limit) + 1.0f) * 0.5f);
        auto c = knobArea_.toFloat().getCentre();
        g.drawLine (c.x, c.y, c.x + std::cos (ang) * 14.0f, c.y + std::sin (ang) * 14.0f, 2.0f);

        auto bar = pitchBarArea_.toFloat();
        g.setColour (style::faint);
        g.drawRect (bar, 1.0f);
        const float x = bar.getX() + bar.getWidth() * ((pitch_ / limit) + 1.0f) * 0.5f;
        g.setColour (style::ink);
        g.fillRect (x - 1.0f, bar.getY(), 2.0f, bar.getHeight());
        g.setFont (style::mono (11.0f));
        g.drawText (juce::String ("-") + juce::String (maxPitch()) + "%",
                    pitchReadArea_, juce::Justification::centredLeft);
        g.drawText (juce::String ("+") + juce::String (maxPitch()) + "%   " + juce::String (pitch_, 0) + "%",
                    pitchReadArea_, juce::Justification::centredRight);

        auto level = levelBarArea_.toFloat();
        g.setColour (style::faint);
        g.drawRect (level, 1.0f);
        if (degrade_)
        {
            g.setColour (style::ink);
            g.fillRect (level.withWidth (level.getWidth() * (level_ / 100.0f)).reduced (1.0f));
        }
        g.setColour (style::ink);
        g.setFont (style::mono (11.0f));
        const char* quality = ! degrade_ ? "STOCK" : (uses_ >= 15 ? "LOW" : "OK");
        g.drawText (juce::String ("LEVEL ") + (degrade_ ? juce::String (juce::roundToInt (level_)) : juce::String ("STOCK")),
                    levelLabelArea_, juce::Justification::centredLeft);
        g.drawText (juce::String (uses_) + " / 15  " + quality,
                    usageArea_.getX(), usageArea_.getY(), usageArea_.getWidth(), usageArea_.getHeight(),
                    juce::Justification::centredLeft);

        g.setFont (style::mono (10.0f));
        g.drawFittedText ("Warning: data is saved on your computer. You are not logged into Wi-Fi. "
                          "Do you want to log into your account and save this? Moving forward, everything you save "
                          "can be on your website account at santoyi.com/DAR1.",
                          wifiArea_.reduced (2), juce::Justification::centredLeft, 3);

        g.setColour (style::ink);
        g.fillRect (sfArea_);
        g.setColour (style::paper);
        g.setFont (style::mono (16.0f, true));
        g.drawFittedText ("SANTOYI\nSF-1A", sfArea_.reduced (8, 10), juce::Justification::centred, 2);
        g.setFont (style::mono (10.0f));
        g.drawText ("KNOBS NOT DRAWN", sfArea_.getX(), sfArea_.getBottom() - 18, sfArea_.getWidth(), 14,
                    juce::Justification::centred);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced (6);
        sfArea_ = r.removeFromRight (156).reduced (0, 2);
        r.removeFromRight (8);

        auto sizes = r.removeFromTop (30);
        sizes.removeFromLeft (78);
        for (int i = 0; i < 6; ++i)
        {
            sizeKeys_[(size_t) i]->setBounds (sizes.removeFromLeft (64).reduced (2, 1));
            sizes.removeFromLeft (2);
        }

        r.removeFromTop (4);
        auto pitch = r.removeFromTop (52);
        pitch.removeFromLeft (78);
        knobArea_ = pitch.removeFromLeft (44).reduced (2, 6);
        pitch.removeFromLeft (6);
        pitchReadArea_ = pitch.removeFromBottom (14);
        pitchBarArea_ = pitch.reduced (0, 4);

        r.removeFromTop (4);
        auto row = r.removeFromTop (36);
        degradeKey_.setBounds (row.removeFromLeft (230).reduced (0, 1));
        row.removeFromLeft (4);
        infoKey_.setBounds (row.removeFromLeft (56).reduced (0, 1));
        row.removeFromLeft (6);
        auto levelCol = row.removeFromLeft (200);
        levelLabelArea_ = levelCol.removeFromTop (14);
        levelBarArea_ = levelCol.reduced (0, 3);
        row.removeFromLeft (6);
        usageArea_ = row.removeFromLeft (108);
        row.removeFromLeft (4);
        reloadKey_.setBounds (row.removeFromLeft (128).reduced (0, 1));

        r.removeFromTop (4);
        wifiArea_ = r;
    }

    void mouseDown (const juce::MouseEvent& e) override { applyDrag (e); }
    void mouseDrag (const juce::MouseEvent& e) override { applyDrag (e); }

private:
    void tell (juce::String s) { if (onMessage) onMessage (std::move (s)); }

    juce::String infoText() const
    {
        if (! degrade_)
            return "Stock mode. The tape does not wear. Some people want the worn sound. Turn degradation mode on.";
        return "The tape head wears with use, and the reel wears too. After 15 recordings the tape is low quality. "
               "Reload gives a fresh tape. The wear is not in the sound yet.";
    }

    int maxPitch() const noexcept { return sizeIndex_ == 0 ? 12 : 50; }

    void setSizeIndex (int i)
    {
        sizeIndex_ = i;
        for (int n = 0; n < 6; ++n)
            sizeKeys_[(size_t) n]->setLit (n == i);
        pitch_ = juce::jlimit ((float) -maxPitch(), (float) maxPitch(), pitch_);
        repaint();
    }

    void applyDrag (const juce::MouseEvent& e)
    {
        if (pitchBarArea_.contains (e.getPosition()) || knobArea_.contains (e.getPosition()))
        {
            const float n = pitchBarArea_.contains (e.getPosition())
                                ? (float) (e.x - pitchBarArea_.getX()) / (float) juce::jmax (1, pitchBarArea_.getWidth())
                                : juce::jlimit (0.0f, 1.0f, 0.5f - (float) (e.y - knobArea_.getCentreY()) / 80.0f);
            const float t = juce::jlimit (0.0f, 1.0f, n);
            pitch_ = ((t * 2.0f) - 1.0f) * (float) maxPitch();
            repaint();
            return;
        }
        if (degrade_ && levelBarArea_.contains (e.getPosition()))
        {
            const float n = (float) (e.x - levelBarArea_.getX()) / (float) juce::jmax (1, levelBarArea_.getWidth());
            level_ = juce::jlimit (0.0f, 100.0f, n * 100.0f);
            repaint();
        }
        if (sfArea_.contains (e.getPosition()))
            tell ("Santoyi SF-1A. One compressor. The knobs are not drawn yet, and the sound is not in the motor yet.");
    }

    std::array<std::unique_ptr<PanelKey>, 6> sizeKeys_;
    PanelKey degradeKey_ { "DEGRADATION: OFF" }, infoKey_ { "INFO" }, reloadKey_ { "RELOAD TAPE" };
    int sizeIndex_ = 5;
    int uses_ = 0;
    bool degrade_ = false;
    float pitch_ = 0.0f;
    float level_ = 40.0f;
    juce::Rectangle<int> knobArea_, pitchBarArea_, pitchReadArea_, levelLabelArea_, levelBarArea_, usageArea_, wifiArea_, sfArea_;
};


// Sequence page. One tape track at open. The circle behind the number arms that track.
// A plain click on the wave enlarges the lane. A drag selects time on the grid.
// The wave is real tape, or a flat center line. 120 BPM is a box. 4/4 opens the meter box.
class InkMenuLook : public juce::LookAndFeel_V4
{
public:
    InkMenuLook()
    {
        setColour (juce::PopupMenu::backgroundColourId, style::paper);
        setColour (juce::PopupMenu::textColourId, style::ink);
        setColour (juce::PopupMenu::highlightedBackgroundColourId, style::ink);
        setColour (juce::PopupMenu::highlightedTextColourId, style::paper);
        setColour (juce::TextEditor::backgroundColourId, style::paper);
        setColour (juce::TextEditor::textColourId, style::ink);
        setColour (juce::TextEditor::highlightColourId, style::ink);
        setColour (juce::TextEditor::highlightedTextColourId, style::paper);
        setColour (juce::TextEditor::outlineColourId, style::ink);
        setColour (juce::TextEditor::focusedOutlineColourId, style::ink);
        setColour (juce::CaretComponent::caretColourId, style::ink);
    }

    void drawPopupMenuBackground (juce::Graphics& g, int width, int height) override
    {
        g.setColour (style::paper);
        g.fillRect (0, 0, width, height);
        g.setColour (style::ink);
        g.drawRect (0, 0, width, height, 1);
    }

    void drawPopupMenuItem (juce::Graphics& g, const juce::Rectangle<int>& area,
                            bool isSeparator, bool isActive, bool isHighlighted, bool isTicked, bool hasSubMenu,
                            const juce::String& text, const juce::String& shortcutKeyText,
                            const juce::Drawable* icon, const juce::Colour* textColour) override
    {
        juce::ignoreUnused (isActive, hasSubMenu, shortcutKeyText, icon, textColour);
        if (isSeparator)
        {
            g.setColour (style::ink);
            g.fillRect (area.getX() + 4, area.getCentreY(), juce::jmax (0, area.getWidth() - 8), 1);
            return;
        }

        if (isHighlighted)
        {
            g.setColour (style::ink);
            g.fillRect (area);
            g.setColour (style::paper);
        }
        else
        {
            g.setColour (style::ink);
        }

        g.setFont (style::mono (12.0f));
        auto textArea = area.reduced (8, 0);
        if (isTicked)
            g.drawText ("*", textArea.removeFromLeft (16), juce::Justification::centredLeft);
        g.drawFittedText (text, textArea, juce::Justification::centredLeft, 1);
    }

    juce::Font getPopupMenuFont() override { return style::mono (12.0f); }
    int getPopupMenuBorderSize() override { return 1; }

    void drawTextEditorOutline (juce::Graphics& g, int width, int height, juce::TextEditor& editor) override
    {
        juce::ignoreUnused (editor);
        g.setColour (style::ink);
        g.drawRect (0, 0, width, height, 1);
    }
};

// Opens under the meter key. X at the top left closes it. The lit row is the current meter.
class MeterBox : public juce::Component
{
public:
    struct Sig { int num; int den; const char* label; };
    static constexpr int kCount = 14;
    static constexpr Sig kSigs[kCount] = {
        { 2, 4, "2/4" }, { 3, 4, "3/4" }, { 4, 4, "4/4" }, { 5, 4, "5/4" },
        { 6, 4, "6/4" }, { 7, 4, "7/4" }, { 2, 2, "2/2" }, { 3, 2, "3/2" },
        { 3, 8, "3/8" }, { 5, 8, "5/8" }, { 6, 8, "6/8" }, { 7, 8, "7/8" },
        { 9, 8, "9/8" }, { 12, 8, "12/8" }
    };

    std::function<void()> onClose;
    std::function<void (int num, int den)> onPick;

    MeterBox()
    {
        setOpaque (true);
        close_.onPress = [this] { if (onClose) onClose(); };
        addAndMakeVisible (close_);
        for (int i = 0; i < kCount; ++i)
        {
            auto key = std::make_unique<PanelKey> (kSigs[i].label);
            key->onPress = [this, i]
            {
                if (onPick)
                    onPick (kSigs[i].num, kSigs[i].den);
            };
            addAndMakeVisible (*key);
            keys_.push_back (std::move (key));
        }
    }

    void setCurrent (int num, int den)
    {
        for (int i = 0; i < kCount; ++i)
            keys_[(size_t) i]->setLit (kSigs[i].num == num && kSigs[i].den == den);
    }

    static int preferredWidth() { return 140; }
    static int preferredHeight()
    {
        return 6 + 22 + 6 + kCount * 22 + (kCount - 1) * 2 + 6;
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (style::paper);
        g.fillRect (getLocalBounds());
        g.setColour (style::ink);
        g.drawRect (getLocalBounds().toFloat(), 1.0f);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced (6);
        close_.setBounds (r.removeFromTop (22).removeFromLeft (22));
        r.removeFromTop (6);
        for (int i = 0; i < kCount; ++i)
        {
            keys_[(size_t) i]->setBounds (r.removeFromTop (22));
            if (i + 1 < kCount)
                r.removeFromTop (2);
        }
    }

private:
    PanelKey close_ { "X" };
    std::vector<std::unique_ptr<PanelKey>> keys_;
};

class SequenceCanvas : public juce::Component,
                       public juce::DragAndDropTarget
{
public:
    static constexpr int kTapeTracks = 16;
    static constexpr double kViewBars = 8.0;
    static constexpr double kCellsPerInch = 3200.0;
    static constexpr int64_t kMaxCells = 2000000;

    std::function<void (int track, bool armed)> onArm;
    std::function<void (int track, int input, int monitor, int output)> onRoute;
    std::function<void (int track)> onTrackRemoved;
    std::function<void (int track)> onOpenDevice;
    std::function<void (int track)> onDeviceCleared;
    std::function<void()> onTracksChanged;
    std::function<void (juce::String)> onMessage;
    std::function<void (int track, double startIn, double endIn, float* mins, float* maxs, int count)> onPeaks;
    std::function<void (int track, double startIn, double endIn, std::vector<float>& dst)> onCopyRange;
    std::function<void (int track, double startIn, const std::vector<float>& src)> onWriteRange;
    std::function<void (int track, double startIn, double endIn)> onEraseRange;
    // Inches of tape. False when the transport will not move (recording or wind).
    std::function<bool (double positionIn)> onLocate;

    SequenceCanvas()
    {
        setLookAndFeel (&menuLook_);
        tracks_.push_back (makeTrack (0));

        bpmKey_.onPress = [this] { beginBpmEdit(); };
        meterKey_.onPress = [this]
        {
            const bool show = ! meterBox_.isVisible();
            if (! show)
            {
                meterBox_.setVisible (false);
                return;
            }
            meterBox_.setCurrent (meterNum_, meterDen_);
            meterBox_.setVisible (true);
            meterBox_.toFront (false);
            placeMeterBox();
        };
        meterBox_.onClose = [this] { meterBox_.setVisible (false); };
        meterBox_.onPick = [this] (int n, int d) { chooseMeter (n, d); };
        meterBox_.setCurrent (meterNum_, meterDen_);
        gridKey_.onPress = [this] { openGridMenu(); };
        tripletKey_.onPress = [this]
        {
            triplet_ = ! triplet_;
            tripletKey_.setLit (triplet_);
            repaint();
        };
        groupKey_.onPress = [this] { groupSelected(); };
        addAndMakeVisible (bpmKey_);
        addAndMakeVisible (meterKey_);
        addAndMakeVisible (gridKey_);
        addAndMakeVisible (tripletKey_);
        addAndMakeVisible (groupKey_);
        addChildComponent (meterBox_);

        editor_.setMultiLine (false);
        editor_.setReturnKeyStartsNewLine (false);
        editor_.setInputRestrictions (32);
        editor_.setFont (style::mono (13.0f));
        editor_.setColour (juce::TextEditor::backgroundColourId, style::paper);
        editor_.setColour (juce::TextEditor::textColourId, style::ink);
        editor_.setColour (juce::TextEditor::highlightColourId, style::ink);
        editor_.setColour (juce::TextEditor::highlightedTextColourId, style::paper);
        editor_.setColour (juce::TextEditor::outlineColourId, style::ink);
        editor_.setColour (juce::TextEditor::focusedOutlineColourId, style::ink);
        editor_.setColour (juce::CaretComponent::caretColourId, style::ink);
        editor_.setJustification (juce::Justification::centredLeft);
        editor_.onReturnKey = [this] { commitRename(); };
        editor_.onEscapeKey = [this] { cancelRename(); };
        editor_.onFocusLost = [this]
        {
            if (editorReady_ && ! committing_)
                commitRename();
        };
        addChildComponent (editor_);
    }

    ~SequenceCanvas() override
    {
        editorReady_ = false;
        committing_ = true;
        editor_.onFocusLost = nullptr;
        editor_.onReturnKey = nullptr;
        editor_.onEscapeKey = nullptr;
        setLookAndFeel (nullptr);
    }

    void publishRoutes()
    {
        for (const auto& t : tracks_)
            publishOne (t);
    }

    // Names come from the open interface, in the order the callback delivers
    // them. The first name is that box's channel 1 when its inputs are on.
    void setInputNames (const juce::StringArray& names)
    {
        if (inputNames_ == names)
            return;
        inputNames_ = names;
        repaint();
    }

    void setArmedDisplay (int track, bool armed)
    {
        if (auto* t = findTrack (track))
        {
            if (t->armed != armed)
            {
                t->armed = armed;
                repaint();
            }
        }
    }

    void setClock (double positionIn, double lengthIn, double speedIps)
    {
        ips_ = speedIps > 0.0 ? speedIps : 30.0;
        if (lengthIn > 0.0)
            tapeSec_ = lengthIn / ips_;
        const double prev = headSec_;
        headSec_ = positionIn / ips_;
        if (headSec_ < 0.0)
            headSec_ = 0.0;

        const bool moving = std::abs (headSec_ - prev) > 1.0e-3;
        if (headSec_ < 0.01 && prev > 0.25)
        {
            viewStart_ = 0.0;
            follow_ = true;
        }
        if (follow_)
            pageWindow (moving);
        clampView();
        repaint();
    }

    bool isEditing() const noexcept { return editor_.isVisible(); }

    int trackCount() const noexcept { return (int) tracks_.size(); }
    int firstTrack() const noexcept { return tracks_.empty() ? -1 : tracks_.front().index; }
    int enlargedTrack() const noexcept { return enlarged_; }
    bool showsTrack (int track) const noexcept { return findTrack (track) != nullptr; }

    bool copySelection()
    {
        if (! hasSelection_ || ! (selB_ > selA_))
        {
            tell ("Nothing copied.");
            return false;
        }

        const double aIn = selA_ * ips_;
        const double bIn = selB_ * ips_;
        const int64_t a = (int64_t) std::floor (aIn * kCellsPerInch);
        const int64_t n = (int64_t) std::floor (bIn * kCellsPerInch) - a;
        if (n > kMaxCells)
        {
            tell ("That cut is too long.");
            return false;
        }
        if (n <= 0)
        {
            tell ("Nothing copied.");
            return false;
        }

        std::vector<float> dst;
        if (onCopyRange)
            onCopyRange (selTrack_, aIn, bIn, dst);
        if (dst.empty())
        {
            tell ("Nothing copied.");
            return false;
        }

        clip_ = std::move (dst);
        return true;
    }

    void cutSelection()
    {
        if (! copySelection())
            return;
        dropStretch (selTrack_);
        if (onEraseRange)
            onEraseRange (selTrack_, selA_ * ips_, selB_ * ips_);
        repaint();
    }

    void pasteClipboard()
    {
        if (clip_.empty())
        {
            tell ("Nothing copied.");
            return;
        }

        const int track = pasteTarget();
        if (track < 0)
        {
            tell ("Nothing copied.");
            return;
        }

        dropStretch (track);
        const double startSec = snapSec (headSec_);
        if (onWriteRange)
            onWriteRange (track, startSec * ips_, clip_);

        selTrack_ = track;
        selA_ = startSec;
        selB_ = startSec + (double) clip_.size() / (ips_ * kCellsPerInch);
        hasSelection_ = selB_ > selA_;
        repaint();
    }

    // A file lands the way a paste does: the selected track, at the playhead.
    // The edit-length cap does not apply. Long files are written in slices so
    // the spare-chunk pool can be refilled between them.
    void importCells (const std::vector<float>& cells)
    {
        if (cells.empty() || ! onWriteRange)
            return;

        const int track = pasteTarget();
        if (track < 0)
            return;

        dropStretch (track);
        const double startSec = snapSec (headSec_);
        if (! (tapeSec_ > startSec))
            return;

        const double cellRate = ips_ * kCellsPerInch;
        if (! (cellRate > 0.0))
            return;

        const auto room = (size_t) std::floor ((tapeSec_ - startSec) * cellRate);
        if (room == 0)
            return;

        const size_t n = std::min (cells.size(), room);
        constexpr size_t kSlice = 32 * 65536;
        const double startIn = startSec * ips_;
        for (size_t off = 0; off < n; off += kSlice)
        {
            const size_t count = std::min (kSlice, n - off);
            const std::vector<float> slice (cells.begin() + (std::ptrdiff_t) off,
                                            cells.begin() + (std::ptrdiff_t) (off + count));
            onWriteRange (track, startIn + (double) off / kCellsPerInch, slice);
        }

        selTrack_ = track;
        selA_ = startSec;
        selB_ = startSec + (double) n / cellRate;
        hasSelection_ = selB_ > selA_;
        repaint();
    }

    void duplicateSelection()
    {
        if (! hasSelection_ || ! (selB_ > selA_))
        {
            tell ("Nothing copied.");
            return;
        }

        const double aIn = selA_ * ips_;
        const double bIn = selB_ * ips_;
        const int64_t a = (int64_t) std::floor (aIn * kCellsPerInch);
        const int64_t n = (int64_t) std::floor (bIn * kCellsPerInch) - a;
        if (n > kMaxCells)
        {
            tell ("That cut is too long.");
            return;
        }
        if (n <= 0)
        {
            tell ("Nothing copied.");
            return;
        }

        std::vector<float> dst;
        if (onCopyRange)
            onCopyRange (selTrack_, aIn, bIn, dst);
        if (dst.empty())
        {
            tell ("Nothing copied.");
            return;
        }

        dropStretch (selTrack_);
        const double startSec = selB_;
        if (onWriteRange)
            onWriteRange (selTrack_, startSec * ips_, dst);
        selA_ = startSec;
        selB_ = startSec + (double) dst.size() / (ips_ * kCellsPerInch);
        hasSelection_ = selB_ > selA_;
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (style::ink);
        g.drawRect (getLocalBounds().toFloat(), 1.0f);

        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);

        g.setColour (style::ink);
        g.setFont (style::mono (12.0f, true));
        g.drawText ("SEQUENCE", 16, 6, 110, 20, juce::Justification::centredLeft);
        for (const auto& ln : lanes)
        {
            if (ln.group)
                paintGroup (g, ln);
            else
                paintTrack (g, ln);
        }

        g.setColour (style::ink);
        g.drawRect (add.toFloat(), 1.0f);
        g.setFont (style::mono (12.0f, true));
        g.drawText (tracks_.size() >= (size_t) kTapeTracks ? "TAPE HOLDS 16 TRACKS" : "ADD TRACK",
                    add, juce::Justification::centred);
    }

    void resized() override
    {
        auto top = getLocalBounds().reduced (8, 4).removeFromTop (24);
        groupKey_.setBounds (top.removeFromRight (88).reduced (0, 1));
        top.removeFromRight (4);
        tripletKey_.setBounds (top.removeFromRight (96).reduced (0, 1));
        top.removeFromRight (4);
        gridKey_.setBounds (top.removeFromRight (124).reduced (0, 1));
        top.removeFromRight (4);
        meterKey_.setBounds (top.removeFromRight (64).reduced (0, 1));
        top.removeFromRight (4);
        bpmKey_.setBounds (top.removeFromRight (100).reduced (0, 1));
        placeMeterBox();
    }

    void mouseMove (const juce::MouseEvent& e) override
    {
        if (resizing_ || dragMarker_ > 0 || scrubbing_)
            return;
        updateHover (e.getPosition());
        if (overMarker (e.getPosition()))
        {
            headCursor_ = false;
            if (! markerCursor_)
            {
                markerCursor_ = true;
                edgeCursor_ = false;
                setMouseCursor (juce::MouseCursor::LeftRightResizeCursor);
            }
            return;
        }
        if (overPlayhead (e.getPosition()))
        {
            if (! headCursor_)
            {
                headCursor_ = true;
                markerCursor_ = false;
                edgeCursor_ = false;
                setMouseCursor (juce::MouseCursor::LeftRightResizeCursor);
            }
            return;
        }
        if (headCursor_ || markerCursor_)
        {
            headCursor_ = false;
            markerCursor_ = false;
            setMouseCursor (juce::MouseCursor::NormalCursor);
        }
        updateEdgeCursor (e.getPosition());
    }

    void mouseExit (const juce::MouseEvent&) override
    {
        hoverLine_ = false;
        if (resizing_ || scrubbing_)
            return;
        edgeCursor_ = false;
        markerCursor_ = false;
        headCursor_ = false;
        setMouseCursor (juce::MouseCursor::NormalCursor);
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        downOnWave_ = false;
        dragging_ = false;
        if (e.getNumberOfClicks() < 2)
        {
            enlargeArmed_ = false;
            dragMarker_ = -1;
            dragStretchTrack_ = -1;
        }

        if (e.mods.isPopupMenu())
        {
            rightClick (e);
            return;
        }

        const auto edge = edgeAt (e.getPosition());
        if (edge.above >= 0)
        {
            beginResize (edge.above, edge.below, e.y);
            return;
        }

        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);
        const auto p = e.getPosition();

        if (add.contains (p))
        {
            addTrack();
            return;
        }

        for (const auto& ln : lanes)
        {
            if (ln.group)
            {
                if (ln.ungroup.contains (p)) { ungroup (ln.groupId); return; }
                if (ln.fold.contains (p))    { toggleFold (ln.groupId); return; }
                if (e.getNumberOfClicks() >= 2 && ln.name.contains (p))
                {
                    beginRenameGroup (ln.groupId, ln.name);
                    return;
                }
                if (ln.row.contains (p))
                {
                    selectGroup (ln.groupId, e.mods.isShiftDown());
                    return;
                }
                continue;
            }

            if (ln.del.contains (p))
            {
                deleteTrack (ln.track);
                return;
            }
            if (! ln.device.isEmpty() && ln.device.contains (p))
            {
                if (onOpenDevice)
                    onOpenDevice (ln.track);
                return;
            }
            if (ln.circle.contains (p))
            {
                toggleArm (ln.track);
                return;
            }
            if (ln.from.contains (p)) { openFromMenu (ln.track); return; }
            if (ln.mon.contains (p))  { openMonMenu (ln.track); return; }
            if (ln.to.contains (p))   { openToMenu (ln.track); return; }
            if (ln.header.contains (p))
            {
                if (e.getNumberOfClicks() >= 2 && ln.name.contains (p))
                    beginRenameTrack (ln.track, ln.name);
                else
                    selectTrack (ln.track, e.mods.isShiftDown());
                return;
            }
            if (ln.wave.contains (p))
            {
                if (e.getNumberOfClicks() >= 2)
                {
                    downOnWave_ = false;
                    return;
                }
                const int marker = markerOnWave (ln, p);
                if (marker > 0)
                {
                    if (const auto* take = findTake (ln.track))
                    {
                        dragStretchTrack_ = ln.track;
                        dragMarker_ = marker;
                        dragMarkerDst_ = take->markers[(size_t) marker].dstIn;
                        downOnWave_ = false;
                        dragging_ = false;
                        markerCursor_ = true;
                        setMouseCursor (juce::MouseCursor::LeftRightResizeCursor);
                        return;
                    }
                }
                if (playheadAt (ln.wave, p.x))
                {
                    scrubbing_ = true;
                    follow_ = false;
                    downOnWave_ = false;
                    dragging_ = false;
                    headCursor_ = true;
                    setMouseCursor (juce::MouseCursor::LeftRightResizeCursor);
                    moveScrub (p.x);
                    return;
                }
                enlargeArmed_ = true;
                enlargedBefore_ = enlarged_;
                downOnWave_ = true;
                dragTrack_ = ln.track;
                dragAnchorSec_ = snapSec (secAt (p.x, ln.wave));
                return;
            }
        }
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (resizing_)
        {
            dragResize (e.y);
            return;
        }
        if (dragMarker_ > 0)
        {
            dragMarkerTo (e.x);
            return;
        }
        if (scrubbing_)
        {
            moveScrub (e.x);
            return;
        }
        if (! downOnWave_)
            return;
        if (e.getDistanceFromDragStart() <= 3.0f)
            return;

        dragging_ = true;
        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);
        const juce::Rectangle<int>* wave = nullptr;
        for (const auto& ln : lanes)
            if (! ln.group && ln.track == dragTrack_)
                wave = &ln.wave;
        if (wave == nullptr)
            return;

        const double b = snapSec (secAt (e.x, *wave));
        selTrack_ = dragTrack_;
        selA_ = juce::jmin (dragAnchorSec_, b);
        selB_ = juce::jmax (dragAnchorSec_, b);
        if (! (selB_ > selA_))
            selB_ = selA_ + stepSec();
        hasSelection_ = true;
        repaint();
    }

    void mouseUp (const juce::MouseEvent& e) override
    {
        if (resizing_)
        {
            resizing_ = false;
            updateEdgeCursor (e.getPosition());
            return;
        }
        if (e.getNumberOfClicks() >= 2)
        {
            downOnWave_ = false;
            dragging_ = false;
            dragMarker_ = -1;
            dragStretchTrack_ = -1;
            scrubbing_ = false;
            return;
        }
        if (scrubbing_)
        {
            scrubbing_ = false;
            downOnWave_ = false;
            dragging_ = false;
            return;
        }
        if (dragMarker_ > 0)
        {
            finishMarkerDrag();
            dragMarker_ = -1;
            dragStretchTrack_ = -1;
            downOnWave_ = false;
            dragging_ = false;
            return;
        }
        if (downOnWave_ && ! dragging_ && e.getDistanceFromDragStart() <= 3.0f)
        {
            for (auto& t : tracks_)
                t.laneH = 0;
            enlarged_ = enlarged_ == dragTrack_ ? -1 : dragTrack_;
            repaint();
        }
        downOnWave_ = false;
        dragging_ = false;
    }

    void mouseDoubleClick (const juce::MouseEvent& e) override
    {
        dragMarker_ = -1;
        dragStretchTrack_ = -1;
        downOnWave_ = false;
        dragging_ = false;

        if (isEditing())
        {
            enlargeArmed_ = false;
            return;
        }

        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);
        const auto p = e.getPosition();
        for (const auto& ln : lanes)
        {
            if (ln.group || ! ln.wave.contains (p))
                continue;
            if (enlargeArmed_)
            {
                enlarged_ = enlargedBefore_;
                enlargeArmed_ = false;
            }
            warpTrack (ln.track);
            return;
        }
        enlargeArmed_ = false;
    }

    // Pinch opens the wave. A vertical swipe does the same. A sideways swipe moves along it.
    void mouseMagnify (const juce::MouseEvent& e, float scaleFactor) override
    {
        if (isEditing())
            return;
        zoomBy ((double) scaleFactor, e.getPosition());
    }

    void mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel) override
    {
        if (bpmKey_.getBounds().contains (e.getPosition()))
        {
            nudgeBpm (wheel);
            return;
        }
        if (isEditing())
            return;

        const float ax = std::abs (wheel.deltaX);
        const float ay = std::abs (wheel.deltaY);
        if (ax < 1.0e-7f && ay < 1.0e-7f)
            return;

        if (ax > ay)
        {
            panBy ((double) wheel.deltaX);
            return;
        }

        const double dy = (double) wheel.deltaY * (wheel.isReversed ? -1.0 : 1.0);
        double factor = std::exp (dy * 1.6);
        factor = juce::jlimit (0.5, 2.0, factor);
        zoomBy (factor, e.getPosition());
    }

    bool isInterestedInDragSource (const SourceDetails& d) override
    {
        return d.description.toString() == "SF-1A";
    }

    void itemDragEnter (const SourceDetails& d) override { moveDrop (d); }
    void itemDragMove (const SourceDetails& d) override { moveDrop (d); }

    void itemDragExit (const SourceDetails&) override
    {
        if (dropHover_ < 0)
            return;
        dropHover_ = -1;
        repaint();
    }

    void itemDropped (const SourceDetails& d) override
    {
        const int track = trackAt (d.localPosition);
        dropHover_ = -1;
        if (auto* t = track >= 0 ? findTrack (track) : nullptr)
        {
            t->sf1a = true;
            if (onOpenDevice)
                onOpenDevice (track);
        }
        repaint();
    }

    // A new recording or a blank reel must not keep a stretch that could
    // write the old audio back onto the tape.
    void dropStretches()
    {
        dragStretchTrack_ = -1;
        dragMarker_ = -1;
        if (stretches_.empty())
            return;
        stretches_.clear();
        repaint();
    }

private:
    struct TrackState
    {
        int index = 0;
        juce::String name;
        int group = -1;
        int input = 0;
        int monitor = 1;
        int output = -1;
        bool armed = false;
        bool sf1a = false;
        int laneH = 0;
    };

    struct GroupState
    {
        int id = 0;
        juce::String name;
        bool collapsed = false;
    };

    struct Lane
    {
        bool group = false;
        int track = -1;
        int groupId = -1;
        bool tall = false;
        juce::Rectangle<int> row, header, wave, del, circle, name, device, fold, ungroup, from, mon, to;
    };

    struct LaneEdge
    {
        int above = -1;
        int below = -1;
    };

    struct StretchMarker
    {
        double srcIn = 0.0;
        double dstIn = 0.0;
    };

    struct StretchTake
    {
        int track = -1;
        double originIn = 0.0;
        double lengthIn = 0.0;
        std::vector<float> source;
        std::vector<StretchMarker> markers;
    };

    enum class RenameKind { none, track, group, bpm };

    static constexpr int kGridCount = 10;
    static constexpr const char* kGridNames[kGridCount] = {
        "8 BARS", "4 BARS", "2 BARS", "1 BAR", "1/2", "1/4", "1/8", "1/16", "1/32", "1/64"
    };
    static constexpr double kGridBeats[kGridCount] = {
        32.0, 16.0, 8.0, 4.0, 2.0, 1.0, 0.5, 0.25, 0.125, 0.0625
    };

    static TrackState makeTrack (int index)
    {
        TrackState t;
        t.index = index;
        t.name = "TRACK " + juce::String (index + 1);
        t.input = index;
        t.monitor = 1;
        t.output = -1;
        return t;
    }

    int storedLaneH (int track) const
    {
        if (const auto* t = findTrack (track))
            return t->laneH;
        return 0;
    }

    LaneEdge edgeAt (juce::Point<int> p) const
    {
        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);
        for (size_t i = 0; i + 1 < lanes.size(); ++i)
        {
            const int lineY = lanes[i].row.getBottom();
            if (p.y < lineY - 5 || p.y > lineY + 5)
                continue;
            if (p.x < lanes[i].row.getX() || p.x >= lanes[i].row.getRight())
                continue;

            int above = -1;
            for (int a = (int) i; a >= 0; --a)
                if (! lanes[(size_t) a].group)
                {
                    above = lanes[(size_t) a].track;
                    break;
                }
            int below = -1;
            for (size_t b = i + 1; b < lanes.size(); ++b)
                if (! lanes[b].group)
                {
                    below = lanes[b].track;
                    break;
                }
            if (above >= 0 && below >= 0)
                return { above, below };
        }
        return {};
    }

    void updateEdgeCursor (juce::Point<int> p)
    {
        const bool on = edgeAt (p).above >= 0;
        if (on == edgeCursor_)
            return;
        edgeCursor_ = on;
        setMouseCursor (on ? juce::MouseCursor::UpDownResizeCursor
                           : juce::MouseCursor::NormalCursor);
    }

    void beginResize (int above, int below, int y)
    {
        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);
        for (const auto& ln : lanes)
            if (! ln.group)
                if (auto* t = findTrack (ln.track))
                    t->laneH = juce::jmax (26, ln.row.getHeight());

        enlarged_ = -1;
        resizing_ = true;
        resizeAbove_ = above;
        resizeBelow_ = below;
        resizeStartY_ = y;
        resizeStartAbove_ = 26;
        resizeStartBelow_ = 26;
        if (const auto* a = findTrack (above))
            resizeStartAbove_ = a->laneH;
        if (const auto* b = findTrack (below))
            resizeStartBelow_ = b->laneH;
        edgeCursor_ = true;
        setMouseCursor (juce::MouseCursor::UpDownResizeCursor);
    }

    void dragResize (int y)
    {
        auto* above = findTrack (resizeAbove_);
        auto* below = findTrack (resizeBelow_);
        if (above == nullptr || below == nullptr)
            return;
        const int sum = resizeStartAbove_ + resizeStartBelow_;
        if (sum < 52)
            return;
        const int h = juce::jlimit (26, sum - 26, resizeStartAbove_ + (y - resizeStartY_));
        above->laneH = h;
        below->laneH = sum - h;
        repaint();
    }

    double secPerBeat() const { return 60.0 / bpm_; }

    // A bar is this many quarter notes. 4/4 is 4. 6/8 is 3. 7/8 is 3.5.
    double quartersPerBar() const
    {
        return meterDen_ > 0 ? (double) meterNum_ * 4.0 / (double) meterDen_ : 4.0;
    }

    double baseWindow() const { return kViewBars * quartersPerBar() * secPerBeat(); }

    // zoom_ 1 is 8 bars. Higher opens the wave. Lower closes it, out to the whole reel.
    double windowSec() const { return baseWindow() / zoom_; }

    void clampZoom()
    {
        const double base = baseWindow();
        if (! (base > 0.0))
            return;
        const double minWin = 0.004;
        const double maxWin = std::max (base, tapeSec_ > 0.5 ? tapeSec_ : base);
        zoom_ = juce::jlimit (base / maxWin, base / minWin, zoom_);
    }

    void clampView()
    {
        const double win = windowSec();
        const double limit = std::max (win, tapeSec_);
        if (! std::isfinite (viewStart_) || viewStart_ < 0.0)
            viewStart_ = 0.0;
        if (viewStart_ > limit - win)
            viewStart_ = std::max (0.0, limit - win);
    }

    void pageWindow (bool moving)
    {
        const double win = windowSec();
        if (! (win > 0.0))
            return;

        // Up close, the playhead stays put and the wave moves under it.
        if (moving && win < baseWindow() * 0.5)
        {
            const double want = headSec_ - win * 0.72;
            viewStart_ = want < 0.0 ? 0.0 : want;
            return;
        }

        if (headSec_ < viewStart_)
        {
            const double pages = std::floor ((viewStart_ - headSec_) / win) + 1.0;
            viewStart_ -= pages * win;
        }
        if (headSec_ >= viewStart_ + win)
        {
            const double pages = std::floor ((headSec_ - viewStart_) / win);
            viewStart_ += pages * win;
        }
        if (viewStart_ < 0.0)
            viewStart_ = 0.0;
    }

    void zoomBy (double factor, juce::Point<int> pos)
    {
        if (! std::isfinite (factor) || factor <= 0.0 || std::abs (factor - 1.0) < 1.0e-4)
            return;

        const double oldWin = windowSec();
        if (! (oldWin > 0.0))
            return;

        double anchor = viewStart_ + oldWin * 0.5;
        double frac = 0.5;
        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);
        bool onWave = false;
        for (const auto& ln : lanes)
        {
            if (ln.group || ! ln.wave.contains (pos))
                continue;
            anchor = secAt (pos.x, ln.wave);
            frac = juce::jlimit (0.0, 1.0, (anchor - viewStart_) / oldWin);
            onWave = true;
            break;
        }
        if (! onWave && headSec_ >= viewStart_ && headSec_ <= viewStart_ + oldWin)
        {
            anchor = headSec_;
            frac = juce::jlimit (0.0, 1.0, (anchor - viewStart_) / oldWin);
        }

        zoom_ *= factor;
        clampZoom();
        const double newWin = windowSec();
        viewStart_ = anchor - frac * newWin;
        clampView();

        const bool headInside = headSec_ >= viewStart_ - 1.0e-6 && headSec_ <= viewStart_ + newWin + 1.0e-6;
        if (! headInside)
            follow_ = false;
        repaint();
    }

    void panBy (double deltaX)
    {
        if (! std::isfinite (deltaX) || deltaX == 0.0)
            return;
        viewStart_ -= deltaX * windowSec();
        clampView();
        follow_ = false;
        repaint();
    }

    void chooseMeter (int num, int den)
    {
        if (num <= 0 || den <= 0)
            return;
        meterNum_ = num;
        meterDen_ = den;
        meterKey_.setLabel (juce::String (num) + "/" + juce::String (den));
        meterBox_.setCurrent (num, den);
        meterBox_.setVisible (false);
        clampZoom();
        if (follow_)
            pageWindow (false);
        clampView();
        repaint();
    }

    void setBpm (int bpm)
    {
        bpm = juce::jlimit (40, 240, bpm);
        bpm_ = (double) bpm;
        bpmKey_.setLabel (juce::String (bpm) + " BPM");
        clampZoom();
        if (follow_)
            pageWindow (false);
        clampView();
        repaint();
    }

    void placeMeterBox()
    {
        if (! meterBox_.isVisible())
            return;
        const int w = MeterBox::preferredWidth();
        const int h = MeterBox::preferredHeight();
        int x = meterKey_.getX();
        int y = meterKey_.getBottom() + 4;
        if (x + w > getWidth() - 4)
            x = juce::jmax (4, getWidth() - 4 - w);
        if (y + h > getHeight() - 4)
            y = juce::jmax (4, getHeight() - 4 - h);
        meterBox_.setBounds (x, y, w, h);
    }

    double stepSec() const
    {
        double beats = kGridBeats[gridIndex_];
        if (gridIndex_ < 4)
            beats *= quartersPerBar() / 4.0;
        double sec = beats * secPerBeat();
        if (triplet_)
            sec *= 2.0 / 3.0;
        return sec;
    }

    double snapSec (double sec) const
    {
        const double step = stepSec();
        if (step <= 0.0)
            return sec;
        return std::round (sec / step) * step;
    }

    double secAt (int x, const juce::Rectangle<int>& wave) const
    {
        const double w = (double) juce::jmax (1, wave.getWidth());
        const double n = juce::jlimit (0.0, 1.0, ((double) x - (double) wave.getX()) / w);
        return viewStart_ + n * windowSec();
    }

    bool playheadAt (const juce::Rectangle<int>& wave, int x) const
    {
        if (wave.getWidth() <= 0)
            return false;
        const double win = windowSec();
        if (! (win > 0.0) || headSec_ < viewStart_ || headSec_ > viewStart_ + win)
            return false;
        const float hx = (float) wave.getX()
                       + (float) ((headSec_ - viewStart_) / win) * (float) wave.getWidth();
        return std::abs ((float) x - hx) <= 5.0f;
    }

    bool overPlayhead (juce::Point<int> p) const
    {
        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);
        for (const auto& ln : lanes)
            if (! ln.group && ln.wave.contains (p) && playheadAt (ln.wave, p.x))
                return true;
        return false;
    }

    void updateHover (juce::Point<int> p)
    {
        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);
        for (const auto& ln : lanes)
        {
            if (ln.group || ! ln.wave.contains (p))
                continue;
            hoverLine_ = true;
            hoverSec_ = secAt (p.x, ln.wave);
            return;
        }
        hoverLine_ = false;
    }

    juce::Rectangle<int> anyWave() const
    {
        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);
        for (const auto& ln : lanes)
            if (! ln.group && ln.wave.getWidth() > 0)
                return ln.wave;
        return {};
    }

    // Move the transport to the pointer. The grid is not used. A refused locate leaves the head.
    void moveScrub (int x)
    {
        const auto wave = anyWave();
        if (wave.isEmpty() || ! (ips_ > 0.0))
            return;
        double sec = secAt (x, wave);
        if (sec < 0.0)
            sec = 0.0;
        if (tapeSec_ > 0.0 && sec > tapeSec_)
            sec = tapeSec_;
        hoverLine_ = true;
        hoverSec_ = sec;
        if (onLocate && onLocate (sec * ips_))
        {
            headSec_ = sec;
            repaint();
        }
    }

    void nudgeBpm (const juce::MouseWheelDetails& wheel)
    {
        double dy = (double) wheel.deltaY;
        if (std::abs (wheel.deltaX) > std::abs (wheel.deltaY))
            dy = (double) wheel.deltaX;
        if (wheel.isReversed)
            dy = -dy;
        if (dy == 0.0)
            return;
        bpmWheel_ += dy;
        int step = 0;
        if (bpmWheel_ >= 0.15)
            step = 1;
        else if (bpmWheel_ <= -0.15)
            step = -1;
        else
            return;
        bpmWheel_ = 0.0;
        setBpm ((int) std::lround (bpm_) + step);
        if (renameKind_ == RenameKind::bpm && editor_.isVisible())
            editor_.setText (juce::String ((int) std::lround (bpm_)), false);
    }

    // Pitch-preserving stretch between markers, from the stored original.
    // A second double-click fits that original again. It does not stretch the stretch.

    StretchTake* findTake (int track)
    {
        for (auto& t : stretches_)
            if (t.track == track)
                return &t;
        return nullptr;
    }

    const StretchTake* findTake (int track) const
    {
        for (const auto& t : stretches_)
            if (t.track == track)
                return &t;
        return nullptr;
    }

    void dropStretch (int track)
    {
        if (dragStretchTrack_ == track)
        {
            dragStretchTrack_ = -1;
            dragMarker_ = -1;
        }
        const auto before = stretches_.size();
        stretches_.erase (std::remove_if (stretches_.begin(), stretches_.end(),
                                          [track] (const StretchTake& t) { return t.track == track; }),
                          stretches_.end());
        if (stretches_.size() != before)
            repaint();
    }

    static int64_t cellsOf (double inches)
    {
        if (! std::isfinite (inches))
            return 0;
        return (int64_t) std::llround (inches * kCellsPerInch);
    }

    int markerX (const Lane& ln, double sec) const
    {
        const double win = windowSec();
        if (! (win > 0.0))
            return ln.wave.getX();
        return ln.wave.getX()
             + (int) std::lround ((sec - viewStart_) / win * (double) ln.wave.getWidth());
    }

    int markerOnWave (const Lane& ln, juce::Point<int> p) const
    {
        const auto* take = findTake (ln.track);
        if (take == nullptr || take->markers.size() < 3 || ! (ips_ > 0.0))
            return -1;
        if (p.y < ln.wave.getY() || p.y > ln.wave.getY() + 12)
            return -1;

        int best = -1;
        int bestDist = 6;
        for (size_t i = 1; i + 1 < take->markers.size(); ++i)
        {
            const int x = markerX (ln, take->markers[i].dstIn / ips_);
            const int d = std::abs (p.x - x);
            if (d <= 5 && d < bestDist)
            {
                bestDist = d;
                best = (int) i;
            }
        }
        return best;
    }

    bool overMarker (juce::Point<int> p) const
    {
        if (stretches_.empty())
            return false;
        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);
        for (const auto& ln : lanes)
        {
            if (ln.group)
                continue;
            if (markerOnWave (ln, p) > 0)
                return true;
        }
        return false;
    }

    void dragMarkerTo (int x)
    {
        auto* take = findTake (dragStretchTrack_);
        if (take == nullptr || dragMarker_ <= 0 || dragMarker_ >= (int) take->markers.size() - 1)
            return;
        if (! (ips_ > 0.0))
            return;

        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);
        const juce::Rectangle<int>* wave = nullptr;
        for (const auto& ln : lanes)
            if (! ln.group && ln.track == dragStretchTrack_)
                wave = &ln.wave;
        if (wave == nullptr)
            return;

        const double step = stepSec();
        if (! (step > 0.0))
            return;

        const double prevSec = take->markers[(size_t) dragMarker_ - 1].dstIn / ips_;
        const double nextSec = take->markers[(size_t) dragMarker_ + 1].dstIn / ips_;
        const double lo = prevSec + 0.55 * step;
        const double hi = nextSec - 0.55 * step;
        // Neighbors on the next grid line leave no open grid point, so the drag stays put.
        if (! (hi > lo))
            return;

        double sec = snapSec (secAt (x, *wave));
        if (! (sec > lo && sec < hi))
        {
            const double inward = sec <= lo ? std::ceil ((lo + 1.0e-9) / step) * step
                                            : std::floor ((hi - 1.0e-9) / step) * step;
            if (! (inward > lo && inward < hi))
                return;
            sec = inward;
        }

        const double dst = sec * ips_;
        auto& marker = take->markers[(size_t) dragMarker_];
        if (std::abs (dst - marker.dstIn) <= 0.5 / kCellsPerInch)
            return;
        marker.dstIn = dst;
        repaint();
    }

    void finishMarkerDrag()
    {
        const auto* take = findTake (dragStretchTrack_);
        if (take == nullptr || dragMarker_ <= 0 || dragMarker_ >= (int) take->markers.size() - 1)
            return;
        const double dst = take->markers[(size_t) dragMarker_].dstIn;
        if (std::abs (dst - dragMarkerDst_) <= 0.5 / kCellsPerInch)
            return;
        bakeSpan (*take, dragMarker_ - 1, dragMarker_ + 1);
    }

    static bool markersDiffer (const std::vector<StretchMarker>& a, const std::vector<StretchMarker>& b)
    {
        if (a.size() != b.size())
            return true;
        for (size_t i = 0; i < a.size(); ++i)
        {
            if (std::abs (a[i].srcIn - b[i].srcIn) > 0.5 / kCellsPerInch)
                return true;
            if (std::abs (a[i].dstIn - b[i].dstIn) > 0.5 / kCellsPerInch)
                return true;
        }
        return false;
    }

    bool markersMoved (const StretchTake& take) const
    {
        for (const auto& m : take.markers)
        {
            const double natural = take.originIn + m.srcIn;
            if (std::abs (m.dstIn - natural) > 0.5 / kCellsPerInch)
                return true;
        }
        return false;
    }

    bool captureTake (int track, StretchTake& take) const
    {
        if (findTrack (track) == nullptr || ! onPeaks || ! onCopyRange || ! (ips_ > 0.0))
            return false;

        const double scanLimit = std::min (tapeSec_, 15.0 * 60.0);
        if (! (scanLimit > 0.0))
            return false;

        constexpr double kWin = 20.0;
        constexpr int kCols = 200;
        constexpr float kThresh = 0.0002f;
        double firstSec = -1.0;
        double lastSec = -1.0;
        std::vector<float> mn ((size_t) kCols), mx ((size_t) kCols);

        for (double w0 = 0.0; w0 < scanLimit; w0 += kWin)
        {
            if (firstSec >= 0.0 && w0 >= lastSec + 3.0)
                break;
            const double w1 = std::min (scanLimit, w0 + kWin);
            if (! (w1 > w0))
                break;

            onPeaks (track, w0 * ips_, w1 * ips_, mn.data(), mx.data(), kCols);
            const double colSec = (w1 - w0) / (double) kCols;
            bool cut = false;
            for (int i = 0; i < kCols; ++i)
            {
                const float level = std::max (std::abs (mn[(size_t) i]), std::abs (mx[(size_t) i]));
                if (level < kThresh)
                    continue;
                const double s = w0 + (double) i * colSec;
                if (lastSec >= 0.0 && s - lastSec >= 3.0)
                {
                    cut = true;
                    break;
                }
                if (firstSec < 0.0)
                    firstSec = s;
                lastSec = s + colSec;
            }
            if (cut)
                break;
        }

        if (firstSec < 0.0 || ! (lastSec > firstSec))
            return false;

        const double aSec = std::max (0.0, firstSec - 0.02);
        double bSec = std::min (scanLimit, lastSec + 0.05);
        const double capEnd = firstSec + 6.0 * 60.0;
        if (bSec > capEnd)
            bSec = capEnd;
        if (bSec - aSec < 0.4)
            return false;

        const double cellRate = ips_ * kCellsPerInch;
        int64_t cell0 = (int64_t) std::floor (aSec * cellRate);
        int64_t cell1 = (int64_t) std::floor (bSec * cellRate);
        const int64_t sound0 = (int64_t) std::floor (firstSec * cellRate);
        const int64_t capCells = sound0 + (int64_t) std::llround (6.0 * 60.0 * cellRate);
        if (cell0 < 0)
            cell0 = 0;
        if (cell1 > capCells)
            cell1 = capCells;
        if (cell1 <= cell0 || (double) (cell1 - cell0) / cellRate < 0.4)
            return false;

        take = {};
        take.track = track;
        take.source.reserve ((size_t) (cell1 - cell0));
        constexpr int64_t kChunk = 1500000;
        int spins = 0;
        for (int64_t c = cell0; c < cell1;)
        {
            if (++spins > 64)
                break;
            const int64_t n = std::min (kChunk, cell1 - c);
            std::vector<float> part;
            onCopyRange (track, (double) c / kCellsPerInch, (double) (c + n) / kCellsPerInch, part);
            if (part.empty())
                break;
            if ((int64_t) part.size() > n)
                part.resize ((size_t) n);
            take.source.insert (take.source.end(), part.begin(), part.end());
            c += (int64_t) part.size();
        }

        if (take.source.empty() || (double) take.source.size() / cellRate < 0.4)
            return false;
        if (take.source.size() > 40000000)
            take.source.resize (40000000);

        take.originIn = (double) cell0 / kCellsPerInch;
        take.lengthIn = (double) take.source.size() / kCellsPerInch;
        return true;
    }

    void placeMarkers (StretchTake& take) const
    {
        take.markers.clear();
        if (! (ips_ > 0.0) || take.source.empty() || ! (take.lengthIn > 0.0))
            return;

        const double cellRate = ips_ * kCellsPerInch;
        const double originSec = take.originIn / ips_;
        const double endSec = (take.originIn + take.lengthIn) / ips_;
        const double step = stepSec();

        StretchMarker start;
        start.srcIn = 0.0;
        start.dstIn = take.originIn;
        StretchMarker end;
        end.srcIn = take.lengthIn;
        end.dstIn = take.originIn + take.lengthIn;
        take.markers.push_back (start);

        if (step > 0.0 && endSec > originSec && take.source.size() <= 40000000)
        {
            const double minGap = std::max (0.05, step * 0.9);
            std::vector<Transient> hits;
            detectTransients (take.source.data(), (int) take.source.size(), cellRate, minGap, hits);

            const double half = step * 0.5;
            double t = std::ceil ((originSec + 1.0e-9) / step) * step;
            for (int guard = 0; t < endSec - 1.0e-9 && guard < 100000; t += step, ++guard)
            {
                if (t - originSec < half || endSec - t < half)
                    continue;

                int bestCell = -1;
                float bestStr = -1.0f;
                for (const auto& h : hits)
                {
                    const double hitSec = originSec + (double) h.cell / cellRate;
                    if (std::abs (hitSec - t) > half)
                        continue;
                    if (h.strength > bestStr)
                    {
                        bestStr = h.strength;
                        bestCell = h.cell;
                    }
                }
                if (bestCell < 0)
                    continue;

                const double srcIn = (double) bestCell / kCellsPerInch;
                const double dstIn = t * ips_;
                if (! (srcIn > take.markers.back().srcIn && srcIn < end.srcIn))
                    continue;
                if (! (dstIn > take.markers.back().dstIn && dstIn < end.dstIn))
                    continue;

                StretchMarker m;
                m.srcIn = srcIn;
                m.dstIn = dstIn;
                take.markers.push_back (m);
            }
        }

        take.markers.push_back (end);
    }

    static void crossfadeJoin (std::vector<float>& dst, const std::vector<float>& seg)
    {
        if (seg.empty())
            return;
        const int xf = (int) std::min<size_t> (32, std::min (dst.size(), seg.size()));
        if (xf <= 0)
        {
            dst.insert (dst.end(), seg.begin(), seg.end());
            return;
        }

        const std::vector<float> left (dst.end() - xf, dst.end());
        const std::vector<float> right (seg.begin(), seg.begin() + xf);
        std::vector<float> segMix = seg;
        for (int i = 0; i < xf; ++i)
        {
            const double t = ((double) i + 0.5) / (double) xf;
            const double w = 0.5 * (0.5 - 0.5 * std::cos (stretch_detail::kPi * t));
            const int other = xf - 1 - i;
            dst[(size_t) ((int) dst.size() - xf + i)] =
                (float) (left[(size_t) i] * (1.0 - w) + right[(size_t) other] * w);
            segMix[(size_t) other] =
                (float) (right[(size_t) other] * (1.0 - w) + left[(size_t) i] * w);
        }
        dst.insert (dst.end(), segMix.begin(), segMix.end());
    }

    void renderSpan (const StretchTake& take, int lo, int hi, std::vector<float>& out) const
    {
        out.clear();
        if (lo < 0 || hi >= (int) take.markers.size() || hi <= lo)
            return;
        const int64_t dst0 = cellsOf (take.markers[(size_t) lo].dstIn);
        const int64_t dst1 = cellsOf (take.markers[(size_t) hi].dstIn);
        if (dst1 <= dst0)
            return;
        out.reserve ((size_t) (dst1 - dst0));

        const int64_t srcN = (int64_t) take.source.size();
        for (int i = lo; i < hi; ++i)
        {
            const auto& a = take.markers[(size_t) i];
            const auto& b = take.markers[(size_t) i + 1];
            int64_t s0 = cellsOf (a.srcIn);
            int64_t s1 = cellsOf (b.srcIn);
            const int64_t d0 = cellsOf (a.dstIn);
            const int64_t d1 = cellsOf (b.dstIn);
            s0 = std::max<int64_t> (0, std::min (s0, srcN));
            s1 = std::max<int64_t> (0, std::min (s1, srcN));
            const int64_t out64 = d1 - d0;
            if (out64 <= 0)
                continue;
            const int64_t in64 = s1 - s0;
            if (in64 <= 0 || in64 > 200000000 || out64 > 200000000)
            {
                out.insert (out.end(), (size_t) out64, 0.0f);
                continue;
            }
            std::vector<float> seg ((size_t) out64);
            stretchSegment (take.source.data() + s0, (int) in64, seg.data(), (int) out64);
            crossfadeJoin (out, seg);
        }

        const auto need = (size_t) (dst1 - dst0);
        if (out.size() < need)
            out.resize (need, 0.0f);
        else if (out.size() > need)
            out.resize (need);
    }

    void writeCells (int track, int64_t startCell, const std::vector<float>& samples)
    {
        if (! onWriteRange || samples.empty() || startCell < 0)
            return;
        constexpr size_t kSlice = 32 * 65536;
        for (size_t off = 0; off < samples.size(); off += kSlice)
        {
            const size_t count = std::min (kSlice, samples.size() - off);
            const std::vector<float> slice (samples.begin() + (std::ptrdiff_t) off,
                                            samples.begin() + (std::ptrdiff_t) (off + count));
            onWriteRange (track, (double) (startCell + (int64_t) off) / kCellsPerInch, slice);
        }
    }

    void bakeSpan (const StretchTake& take, int lo, int hi)
    {
        if (lo < 0 || hi <= lo || hi >= (int) take.markers.size())
            return;
        std::vector<float> out;
        renderSpan (take, lo, hi, out);
        if (out.empty())
            return;
        writeCells (take.track, cellsOf (take.markers[(size_t) lo].dstIn), out);
    }

    void warpTrack (int track)
    {
        if (findTrack (track) == nullptr || ! (ips_ > 0.0))
            return;

        StretchTake* existing = findTake (track);
        StretchTake fresh;
        StretchTake* take = existing;
        if (take == nullptr)
        {
            if (! captureTake (track, fresh))
                return;
            take = &fresh;
        }

        const double cellRate = ips_ * kCellsPerInch;
        const double dur = (double) take->source.size() / cellRate;
        if (dur < 0.4 || take->source.size() > 40000000)
            return;

        if (dur >= 2.0)
        {
            const int bpm = detectBpm (take->source.data(), (int) take->source.size(), cellRate);
            if (bpm > 0)
                setBpm (bpm);
        }

        if (existing == nullptr)
        {
            placeMarkers (fresh);
            if (fresh.markers.size() >= 2 && markersMoved (fresh))
                bakeSpan (fresh, 0, (int) fresh.markers.size() - 1);
            stretches_.push_back (std::move (fresh));
        }
        else
        {
            const auto old = existing->markers;
            placeMarkers (*existing);
            if (existing->markers.size() >= 2 && markersDiffer (old, existing->markers))
                bakeSpan (*existing, 0, (int) existing->markers.size() - 1);
        }
        repaint();
    }

    void paintMarkers (juce::Graphics& g, const Lane& ln) const
    {
        const auto* take = findTake (ln.track);
        if (take == nullptr || take->markers.empty() || ! (ips_ > 0.0))
            return;
        const double win = windowSec();
        if (! (win > 0.0) || ln.wave.getWidth() <= 0)
            return;

        g.setColour (style::ink);
        const int n = (int) take->markers.size();
        for (int i = 0; i < n; ++i)
        {
            const double sec = take->markers[(size_t) i].dstIn / ips_;
            const float x = (float) ln.wave.getX()
                          + (float) ((sec - viewStart_) / win) * (float) ln.wave.getWidth();
            if (x < (float) ln.wave.getX() - 8.0f || x > (float) ln.wave.getRight() + 8.0f)
                continue;
            if (i == 0 || i == n - 1)
            {
                g.drawLine (x, (float) ln.wave.getY(), x, (float) ln.wave.getBottom(), 1.0f);
            }
            else
            {
                g.drawRect (juce::Rectangle<float> (x - 3.5f, (float) ln.wave.getY(), 7.0f, 7.0f), 1.0f);
            }
        }
    }

    void tell (juce::String s)
    {
        if (onMessage)
            onMessage (std::move (s));
    }

    void publishOne (const TrackState& t)
    {
        if (onRoute)
            onRoute (t.index, t.input, t.monitor, t.output);
    }

    juce::String inputLabel (int index) const
    {
        if (juce::isPositiveAndBelow (index, inputNames_.size()))
            return inputNames_[index];
        return "IN " + juce::String (index + 1);
    }

    const TrackState* findTrack (int index) const
    {
        for (const auto& t : tracks_)
            if (t.index == index)
                return &t;
        return nullptr;
    }

    TrackState* findTrack (int index)
    {
        for (auto& t : tracks_)
            if (t.index == index)
                return &t;
        return nullptr;
    }

    const GroupState* findGroup (int id) const
    {
        for (const auto& g : groups_)
            if (g.id == id)
                return &g;
        return nullptr;
    }

    GroupState* findGroup (int id)
    {
        for (auto& g : groups_)
            if (g.id == id)
                return &g;
        return nullptr;
    }

    bool isSelected (int track) const
    {
        for (int s : selected_)
            if (s == track)
                return true;
        return false;
    }

    bool allMembersSelected (int gid) const
    {
        int n = 0;
        for (const auto& t : tracks_)
        {
            if (t.group != gid)
                continue;
            ++n;
            if (! isSelected (t.index))
                return false;
        }
        return n > 0;
    }

    bool groupCollapsed (int gid) const
    {
        if (const auto* g = findGroup (gid))
            return g->collapsed;
        return false;
    }

    void selectTrack (int track, bool shift)
    {
        if (! shift)
        {
            selected_.clear();
            selected_.push_back (track);
        }
        else if (isSelected (track))
        {
            selected_.erase (std::remove (selected_.begin(), selected_.end(), track), selected_.end());
        }
        else
        {
            selected_.push_back (track);
        }
        repaint();
    }

    void selectGroup (int gid, bool shift)
    {
        if (! shift)
            selected_.clear();
        for (const auto& t : tracks_)
            if (t.group == gid && ! isSelected (t.index))
                selected_.push_back (t.index);
        repaint();
    }

    void toggleArm (int track)
    {
        auto* t = findTrack (track);
        if (t == nullptr)
            return;
        t->armed = ! t->armed;
        if (onArm)
            onArm (track, t->armed);
        repaint();
    }

    int pasteTarget() const
    {
        if (hasSelection_ && findTrack (selTrack_) != nullptr)
            return selTrack_;
        if (selected_.size() == 1 && findTrack (selected_.front()) != nullptr)
            return selected_.front();
        if (enlarged_ >= 0 && findTrack (enlarged_) != nullptr)
            return enlarged_;
        if (! tracks_.empty())
            return tracks_.front().index;
        return -1;
    }

    void addTrack()
    {
        if ((int) tracks_.size() >= kTapeTracks)
        {
            tell ("The tape holds 16 tracks.");
            return;
        }
        for (int i = 0; i < kTapeTracks; ++i)
        {
            if (! showsTrack (i))
            {
                auto t = makeTrack (i);
                tracks_.push_back (t);
                publishOne (t);
                if (onTracksChanged)
                    onTracksChanged();
                repaint();
                return;
            }
        }
    }

    void deleteTrack (int track)
    {
        if (renameKind_ == RenameKind::track && renameId_ == track)
            cancelRename();

        dropStretch (track);
        tracks_.erase (std::remove_if (tracks_.begin(), tracks_.end(),
                                       [track] (const TrackState& t) { return t.index == track; }),
                       tracks_.end());
        if (onDeviceCleared)
            onDeviceCleared (track);
        selected_.erase (std::remove (selected_.begin(), selected_.end(), track), selected_.end());
        if (enlarged_ == track)
            enlarged_ = -1;
        if (selTrack_ == track)
            hasSelection_ = false;

        dissolveSmallGroups();
        if (onTrackRemoved)
            onTrackRemoved (track);
        if (onTracksChanged)
            onTracksChanged();
        repaint();
    }

    void groupSelected()
    {
        if ((int) selected_.size() < 2)
        {
            tell ("Select two tracks, then group them.");
            return;
        }

        int shared = -1;
        bool same = true;
        for (int id : selected_)
        {
            const auto* t = findTrack (id);
            if (t == nullptr)
            {
                same = false;
                break;
            }
            if (shared < 0)
                shared = t->group;
            else if (t->group != shared)
                same = false;
        }
        if (same && shared >= 0)
        {
            int members = 0;
            for (const auto& t : tracks_)
                if (t.group == shared)
                    ++members;
            if (members == (int) selected_.size())
                return;
        }

        std::vector<TrackState> picked;
        std::vector<TrackState> rest;
        int insertAt = 0;
        bool found = false;
        for (const auto& t : tracks_)
        {
            if (isSelected (t.index))
            {
                if (! found)
                {
                    insertAt = (int) rest.size();
                    found = true;
                }
                picked.push_back (t);
            }
            else
            {
                rest.push_back (t);
            }
        }
        if ((int) picked.size() < 2)
        {
            tell ("Select two tracks, then group them.");
            return;
        }

        const int gid = nextGroup_++;
        GroupState g;
        g.id = gid;
        g.name = "GROUP " + juce::String (gid);
        groups_.push_back (g);
        for (auto& t : picked)
            t.group = gid;

        if (insertAt < 0)
            insertAt = 0;
        if (insertAt > (int) rest.size())
            insertAt = (int) rest.size();
        rest.insert (rest.begin() + insertAt, picked.begin(), picked.end());
        tracks_ = std::move (rest);
        dissolveSmallGroups();
        repaint();
    }

    void ungroup (int gid)
    {
        for (auto& t : tracks_)
            if (t.group == gid)
                t.group = -1;
        if (renameKind_ == RenameKind::group && renameId_ == gid)
            cancelRename();
        groups_.erase (std::remove_if (groups_.begin(), groups_.end(),
                                       [gid] (const GroupState& g) { return g.id == gid; }),
                       groups_.end());
        repaint();
    }

    void toggleFold (int gid)
    {
        auto* g = findGroup (gid);
        if (g == nullptr)
            return;
        g->collapsed = ! g->collapsed;
        if (g->collapsed)
        {
            if (renameKind_ == RenameKind::group && renameId_ == gid)
                cancelRename();
            if (renameKind_ == RenameKind::track)
                if (const auto* t = findTrack (renameId_))
                    if (t->group == gid)
                        cancelRename();
        }
        repaint();
    }

    void dissolveSmallGroups()
    {
        std::vector<int> drop;
        for (const auto& g : groups_)
        {
            int n = 0;
            for (const auto& t : tracks_)
                if (t.group == g.id)
                    ++n;
            if (n < 2)
                drop.push_back (g.id);
        }
        for (int id : drop)
        {
            for (auto& t : tracks_)
                if (t.group == id)
                    t.group = -1;
            if (renameKind_ == RenameKind::group && renameId_ == id)
                cancelRename();
            groups_.erase (std::remove_if (groups_.begin(), groups_.end(),
                                           [id] (const GroupState& g) { return g.id == id; }),
                           groups_.end());
        }
    }

    void beginRenameTrack (int track, juce::Rectangle<int> bounds)
    {
        if (findTrack (track) == nullptr)
            return;
        if (isEditing() && renameKind_ == RenameKind::bpm)
            commitRename();
        selectTrack (track, false);
        editor_.setInputRestrictions (32);
        editor_.setJustification (juce::Justification::centredLeft);
        openEditor (findTrack (track)->name, RenameKind::track, track, bounds);
    }

    void beginRenameGroup (int gid, juce::Rectangle<int> bounds)
    {
        const auto* g = findGroup (gid);
        if (g == nullptr)
            return;
        if (isEditing() && renameKind_ == RenameKind::bpm)
            commitRename();
        editor_.setInputRestrictions (32);
        editor_.setJustification (juce::Justification::centredLeft);
        openEditor (g->name, RenameKind::group, gid, bounds);
    }

    void beginBpmEdit()
    {
        if (isEditing() && renameKind_ != RenameKind::bpm)
            commitRename();
        else if (isEditing())
            return;
        editor_.setInputRestrictions (3, "0123456789");
        editor_.setJustification (juce::Justification::centred);
        openEditor (juce::String ((int) std::lround (bpm_)), RenameKind::bpm, -1, bpmKey_.getBounds());
    }

    void openEditor (const juce::String& text, RenameKind kind, int id, juce::Rectangle<int> bounds)
    {
        editorReady_ = false;
        renameKind_ = kind;
        renameId_ = id;
        editor_.setText (text, false);
        editor_.setBounds (bounds);
        editor_.setVisible (true);
        editor_.toFront (false);
        editor_.grabKeyboardFocus();
        editor_.selectAll();

        juce::Component::SafePointer<SequenceCanvas> safe (this);
        juce::MessageManager::callAsync ([safe]
        {
            if (safe != nullptr && safe->editor_.isVisible())
                safe->editorReady_ = true;
        });
    }

    void commitRename()
    {
        if (committing_ || ! editor_.isVisible())
            return;
        committing_ = true;
        const juce::String typed = editor_.getText().trim();
        const auto kind = renameKind_;
        const int id = renameId_;
        editorReady_ = false;
        editor_.setVisible (false);
        renameKind_ = RenameKind::none;
        editor_.setInputRestrictions (32);
        editor_.setJustification (juce::Justification::centredLeft);

        if (kind == RenameKind::bpm)
        {
            if (typed.isNotEmpty())
                setBpm (typed.getIntValue());
        }
        else if (kind == RenameKind::track)
        {
            if (auto* t = findTrack (id))
                t->name = typed.isEmpty() ? ("TRACK " + juce::String (id + 1)) : typed;
        }
        else if (kind == RenameKind::group)
        {
            if (auto* g = findGroup (id))
                g->name = typed.isEmpty() ? ("GROUP " + juce::String (id)) : typed;
        }
        committing_ = false;
        repaint();
    }

    void cancelRename()
    {
        if (committing_)
            return;
        committing_ = true;
        editorReady_ = false;
        editor_.setVisible (false);
        renameKind_ = RenameKind::none;
        editor_.setInputRestrictions (32);
        editor_.setJustification (juce::Justification::centredLeft);
        committing_ = false;
        repaint();
    }

    void rightClick (const juce::MouseEvent& e)
    {
        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);
        for (const auto& ln : lanes)
        {
            if (ln.group || ! ln.wave.contains (e.getPosition()))
                continue;

            const double sec = secAt (e.x, ln.wave);
            const double step = stepSec();
            const bool inside = hasSelection_ && selTrack_ == ln.track && sec >= selA_ && sec < selB_;
            if (! inside)
            {
                const double cellA = std::floor (sec / step) * step;
                selTrack_ = ln.track;
                selA_ = cellA;
                selB_ = cellA + step;
                hasSelection_ = true;
                repaint();
            }
            showEditMenu();
            return;
        }
    }

    void showEditMenu()
    {
        juce::PopupMenu m;
        m.setLookAndFeel (&menuLook_);
        m.addItem (1, "CUT");
        m.addItem (2, "COPY");
        m.addItem (3, "PASTE");
        juce::Component::SafePointer<SequenceCanvas> safe (this);
        m.showMenuAsync (juce::PopupMenu::Options().withMousePosition(),
                         [safe] (int result)
                         {
                             if (safe == nullptr)
                                 return;
                             if (result == 1)      safe->cutSelection();
                             else if (result == 2) safe->copySelection();
                             else if (result == 3) safe->pasteClipboard();
                         });
    }

    void openGridMenu()
    {
        juce::PopupMenu m;
        m.setLookAndFeel (&menuLook_);
        for (int i = 0; i < kGridCount; ++i)
            m.addItem (i + 1, kGridNames[i], true, i == gridIndex_);
        juce::Component::SafePointer<SequenceCanvas> safe (this);
        m.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&gridKey_),
                         [safe] (int result)
                         {
                             if (safe == nullptr || result <= 0 || result > kGridCount)
                                 return;
                             safe->gridIndex_ = result - 1;
                             safe->gridKey_.setLabel (juce::String ("GRID ") + kGridNames[safe->gridIndex_]);
                             safe->repaint();
                         });
    }

    void openFromMenu (int track)
    {
        const auto* t = findTrack (track);
        if (t == nullptr)
            return;
        juce::PopupMenu m;
        m.setLookAndFeel (&menuLook_);
        const int n = inputNames_.size();
        if (n <= 0)
            m.addItem (1, "IN 1", true, t->input == 0);
        else
            for (int i = 0; i < n; ++i)
                m.addItem (i + 1, inputNames_[i], true, t->input == i);
        juce::Component::SafePointer<SequenceCanvas> safe (this);
        m.showMenuAsync (juce::PopupMenu::Options().withMousePosition(),
                         [safe, track, n] (int result)
                         {
                             const int limit = n <= 0 ? 1 : n;
                             if (safe == nullptr || result <= 0 || result > limit)
                                 return;
                             safe->setInput (track, result - 1);
                         });
    }

    void openMonMenu (int track)
    {
        const auto* t = findTrack (track);
        if (t == nullptr)
            return;
        juce::PopupMenu m;
        m.setLookAndFeel (&menuLook_);
        m.addItem (1, "OFF", true, t->monitor == 0);
        m.addItem (2, "AUTO", true, t->monitor == 1);
        m.addItem (3, "IN", true, t->monitor == 2);
        juce::Component::SafePointer<SequenceCanvas> safe (this);
        m.showMenuAsync (juce::PopupMenu::Options().withMousePosition(),
                         [safe, track] (int result)
                         {
                             if (safe == nullptr || result <= 0 || result > 3)
                                 return;
                             safe->setMonitor (track, result - 1);
                         });
    }

    void openToMenu (int track)
    {
        const auto* t = findTrack (track);
        if (t == nullptr)
            return;
        juce::PopupMenu m;
        m.setLookAndFeel (&menuLook_);
        m.addItem (1, "MASTER", true, t->output < 0);
        for (int i = 0; i < 16; ++i)
            m.addItem (i + 2, "OUT " + juce::String (i + 1), true, t->output == i);
        juce::Component::SafePointer<SequenceCanvas> safe (this);
        m.showMenuAsync (juce::PopupMenu::Options().withMousePosition(),
                         [safe, track] (int result)
                         {
                             if (safe == nullptr || result <= 0)
                                 return;
                             safe->setOutput (track, result == 1 ? -1 : result - 2);
                         });
    }

    void setInput (int track, int input)
    {
        if (auto* t = findTrack (track))
        {
            t->input = input;
            publishOne (*t);
            repaint();
        }
    }

    void setMonitor (int track, int monitor)
    {
        if (auto* t = findTrack (track))
        {
            t->monitor = monitor;
            publishOne (*t);
            repaint();
        }
    }

    void setOutput (int track, int output)
    {
        if (auto* t = findTrack (track))
        {
            t->output = output;
            publishOne (*t);
            repaint();
        }
    }

    int trackAt (juce::Point<int> p) const
    {
        std::vector<Lane> lanes;
        juce::Rectangle<int> add;
        layout (lanes, add);
        for (const auto& ln : lanes)
            if (! ln.group && ln.row.contains (p))
                return ln.track;
        return -1;
    }

    void moveDrop (const SourceDetails& d)
    {
        const int track = trackAt (d.localPosition);
        if (track == dropHover_)
            return;
        dropHover_ = track;
        repaint();
    }

    void layout (std::vector<Lane>& lanes, juce::Rectangle<int>& add) const
    {
        auto area = getLocalBounds().reduced (8);
        area.removeFromTop (28);
        add = area.removeFromBottom (28);
        if (area.getHeight() > 4)
            area.removeFromBottom (4);

        struct RowSpec
        {
            bool isGroup = false;
            int track = -1;
            int groupId = -1;
            int h = 0;
        };
        std::vector<RowSpec> rows;

        for (size_t i = 0; i < tracks_.size();)
        {
            if (tracks_[i].group >= 0)
            {
                const int gid = tracks_[i].group;
                rows.push_back ({ true, -1, gid, 24 });
                const bool collapsed = groupCollapsed (gid);
                while (i < tracks_.size() && tracks_[i].group == gid)
                {
                    if (! collapsed)
                        rows.push_back ({ false, tracks_[i].index, gid, 0 });
                    ++i;
                }
            }
            else
            {
                rows.push_back ({ false, tracks_[i].index, -1, 0 });
                ++i;
            }
        }

        int groupPx = 0;
        int trackRows = 0;
        for (const auto& r : rows)
        {
            if (r.isGroup)
                groupPx += 24;
            else
                ++trackRows;
        }

        int usable = area.getHeight() - groupPx;
        if (usable < 0)
            usable = 0;

        const int thin = 26;
        auto splitEven = [&]()
        {
            if (trackRows <= 0)
                return;
            const int each = usable / trackRows;
            const int rem = usable - each * trackRows;
            int seen = 0;
            for (auto& r : rows)
            {
                if (r.isGroup)
                    continue;
                ++seen;
                r.h = juce::jmax (1, each + (seen == trackRows ? rem : 0));
            }
        };

        bool manual = false;
        for (const auto& r : rows)
            if (! r.isGroup && storedLaneH (r.track) > 0)
                manual = true;

        if (manual && trackRows > 0 && usable >= thin * trackRows)
        {
            int sum = 0;
            for (auto& r : rows)
            {
                if (r.isGroup)
                    continue;
                int h = storedLaneH (r.track);
                if (h < thin)
                    h = thin;
                r.h = h;
                sum += h;
            }
            if (sum != usable && sum > 0)
            {
                int used = 0;
                int seen = 0;
                for (auto& r : rows)
                {
                    if (r.isGroup)
                        continue;
                    ++seen;
                    if (seen == trackRows)
                        r.h = usable - used;
                    else
                    {
                        r.h = (int) std::lround ((double) r.h * (double) usable / (double) sum);
                        used += r.h;
                    }
                }
            }
            int total = 0;
            for (const auto& r : rows)
                if (! r.isGroup)
                    total += r.h;
            if (total != usable)
                splitEven();
        }
        else if (! manual)
        {
            bool enlargedVisible = false;
            for (const auto& r : rows)
                if (! r.isGroup && r.track == enlarged_)
                    enlargedVisible = true;

            int bigH = 0;
            if (enlargedVisible && trackRows > 1)
            {
                bigH = usable - thin * (trackRows - 1);
                if (bigH < thin * 3)
                    bigH = 0;
            }

            if (bigH > 0)
            {
                for (auto& r : rows)
                    if (! r.isGroup)
                        r.h = r.track == enlarged_ ? bigH : thin;
            }
            else
                splitEven();
        }
        else
            splitEven();

        bool anyTall = false;
        for (const auto& r : rows)
            if (! r.isGroup && r.h >= 88)
                anyTall = true;
        const int headerW = anyTall ? 268 : 156;

        int y = area.getY();
        for (const auto& r : rows)
        {
            Lane ln;
            ln.group = r.isGroup;
            ln.track = r.track;
            ln.groupId = r.groupId;
            ln.tall = ! r.isGroup && r.h >= 88;
            const int h = juce::jmax (1, r.h);
            ln.row = { area.getX(), y, area.getWidth(), h };
            ln.header = ln.row.withWidth (juce::jmin (headerW, ln.row.getWidth()));
            ln.wave = ln.row.withTrimmedLeft (ln.header.getWidth()).withTrimmedRight (64);

            if (r.isGroup)
            {
                ln.fold = { ln.header.getX() + 4, y + (h - 14) / 2, 14, 14 };
                ln.ungroup = { ln.header.getRight() - 78, y + (h - 16) / 2, 74, 16 };
                const int nameX = ln.fold.getRight() + 4;
                ln.name = { nameX, y, juce::jmax (1, ln.ungroup.getX() - nameX - 4), h };
            }
            else
            {
                const int delH = juce::jmin (22, juce::jmax (1, h - 4));
                ln.del = { ln.row.getRight() - 60, y + 2, 56, delH };
                int cd = h >= 40 ? 28 : 22;
                cd = juce::jmin (cd, juce::jmax (8, h - 2));
                int nameRight = ln.header.getRight() - 4;
                if (const auto* tr = findTrack (r.track))
                {
                    if (tr->sf1a && ln.header.getWidth() >= 130)
                    {
                        const int dw = 52;
                        const int dx = ln.header.getRight() - 4 - dw;
                        if (ln.tall)
                            ln.device = { dx, y + 8, dw, 16 };
                        else
                            ln.device = { dx, y + 6, dw, juce::jmax (12, h - 12) };
                        nameRight = ln.device.getX() - 2;
                    }
                }
                if (ln.tall)
                {
                    ln.circle = { ln.header.getX() + 4, y + 2, cd, cd };
                    const int nameX = ln.circle.getRight() + 6;
                    ln.name = { nameX, ln.circle.getY(), juce::jmax (1, nameRight - nameX), cd };
                    const int ioX = ln.header.getX() + 4;
                    const int ioW = juce::jmax (1, ln.header.getWidth() - 8);
                    int ioY = ln.circle.getBottom() + 4;
                    int ioH = 18;
                    const int remain = h - (ioY - y) - 2;
                    if (remain < ioH * 3 + 8)
                        ioH = juce::jmax (12, (remain - 8) / 3);
                    const int step = ioH + 2;
                    ln.from = { ioX, ioY, ioW, ioH };
                    ln.mon  = { ioX, ioY + step, ioW, ioH };
                    ln.to   = { ioX, ioY + step * 2, ioW, ioH };
                }
                else
                {
                    ln.circle = { ln.header.getX() + 4, y + (h - cd) / 2, cd, cd };
                    const int nameX = ln.circle.getRight() + 6;
                    ln.name = { nameX, y, juce::jmax (1, nameRight - nameX), h };
                }
            }

            lanes.push_back (ln);
            y += r.h;
        }
    }

    void paintGroup (juce::Graphics& g, const Lane& ln) const
    {
        g.setColour (style::ink);
        g.drawRect (ln.row.toFloat(), 1.0f);
        g.drawRect (ln.fold.toFloat(), 1.0f);
        auto f = ln.fold.toFloat().reduced (3.0f);
        g.drawLine (f.getX(), f.getCentreY(), f.getRight(), f.getCentreY(), 1.0f);
        if (groupCollapsed (ln.groupId))
            g.drawLine (f.getCentreX(), f.getY(), f.getCentreX(), f.getBottom(), 1.0f);

        juce::String name = "GROUP";
        if (const auto* gr = findGroup (ln.groupId))
            name = gr->name;
        g.setFont (style::mono (12.0f, true));
        g.drawFittedText (name, ln.name.reduced (2, 0), juce::Justification::centredLeft, 1);
        if (allMembersSelected (ln.groupId))
            g.drawRect (ln.name.toFloat(), 2.0f);

        g.drawRect (ln.ungroup.toFloat(), 1.0f);
        g.setFont (style::mono (11.0f));
        g.drawFittedText ("UNGROUP", ln.ungroup, juce::Justification::centred, 1);
    }

    void paintTrack (juce::Graphics& g, const Lane& ln) const
    {
        const auto* t = findTrack (ln.track);
        if (t == nullptr)
            return;

        const bool big = ln.track == enlarged_;
        g.setColour (style::ink);
        g.drawRect (ln.row.toFloat(), big ? 2.0f : 1.0f);

        auto circle = ln.circle.toFloat();
        if (t->armed)
        {
            g.setColour (juce::Colour (0xffff073a));
            g.fillEllipse (circle);
            g.setColour (style::paper);
        }
        else
        {
            g.setColour (style::ink);
            g.drawEllipse (circle.reduced (0.5f), 1.5f);
        }
        g.setFont (style::mono (ln.tall ? 13.0f : 11.0f, true));
        g.drawFittedText (juce::String (ln.track + 1), ln.circle, juce::Justification::centred, 1);

        g.setColour (style::ink);
        g.setFont (style::mono (12.0f, true));
        g.drawFittedText (t->name, ln.name.reduced (2, 0), juce::Justification::centredLeft, 1);
        if (isSelected (ln.track))
            g.drawRect (ln.name.toFloat(), 2.0f);

        if (! ln.device.isEmpty())
        {
            g.setColour (style::ink);
            g.drawRect (ln.device.toFloat(), 1.0f);
            g.setFont (style::mono (10.0f));
            g.drawFittedText ("SF-1A", ln.device, juce::Justification::centred, 1);
        }

        if (ln.tall)
        {
            const char* mon = t->monitor == 0 ? "OFF" : t->monitor == 2 ? "IN" : "AUTO";
            const juce::String dest = t->output < 0 ? juce::String ("MASTER")
                                                    : ("OUT " + juce::String (t->output + 1));
            g.setFont (style::mono (11.0f));
            paintIo (g, ln.from, "AUDIO FROM  " + inputLabel (t->input));
            paintIo (g, ln.mon, juce::String ("MONITOR  ") + mon);
            paintIo (g, ln.to, "AUDIO TO  " + dest);
        }

        g.setColour (style::ink);
        g.drawRect (ln.del.toFloat(), 1.0f);
        g.setFont (style::mono (11.0f));
        g.drawFittedText ("DEL", ln.del, juce::Justification::centred, 1);

        g.saveState();
        g.reduceClipRegion (ln.wave);
        paintGrid (g, ln.wave);

        g.setColour (style::faint);
        g.drawLine ((float) ln.wave.getX(), (float) ln.wave.getCentreY(),
                    (float) ln.wave.getRight(), (float) ln.wave.getCentreY(), 1.0f);

        const int n = juce::jmax (1, ln.wave.getWidth());
        peakMin_.assign ((size_t) n, 0.0f);
        peakMax_.assign ((size_t) n, 0.0f);
        if (onPeaks)
            onPeaks (ln.track, viewStart_ * ips_, (viewStart_ + windowSec()) * ips_,
                     peakMin_.data(), peakMax_.data(), n);

        g.setColour (style::ink);
        const float mid = (float) ln.wave.getCentreY();
        const float half = (float) ln.wave.getHeight() * 0.45f;
        for (int i = 0; i < n; ++i)
        {
            const float mn = peakMin_[(size_t) i];
            const float mx = peakMax_[(size_t) i];
            if (mn == 0.0f && mx == 0.0f)
                continue;
            float y1 = mid - mx * half;
            float y2 = mid - mn * half;
            if (std::abs (y2 - y1) < 1.0f)
            {
                const float c = (y1 + y2) * 0.5f;
                y1 = c - 0.5f;
                y2 = c + 0.5f;
            }
            g.drawLine ((float) (ln.wave.getX() + i) + 0.5f, y1,
                        (float) (ln.wave.getX() + i) + 0.5f, y2, 1.0f);
        }

        if (hasSelection_ && selTrack_ == ln.track)
        {
            const float x1 = (float) ln.wave.getX()
                           + (float) ((selA_ - viewStart_) / windowSec()) * (float) ln.wave.getWidth();
            const float x2 = (float) ln.wave.getX()
                           + (float) ((selB_ - viewStart_) / windowSec()) * (float) ln.wave.getWidth();
            auto sel = juce::Rectangle<float> (juce::jmin (x1, x2), (float) ln.wave.getY(),
                                               std::abs (x2 - x1), (float) ln.wave.getHeight());
            sel = sel.getIntersection (ln.wave.toFloat());
            if (! sel.isEmpty())
                g.drawRect (sel, 2.0f);
        }

        if (hoverLine_ && hoverSec_ >= viewStart_ && hoverSec_ <= viewStart_ + windowSec())
        {
            const float x = (float) ln.wave.getX()
                          + (float) ((hoverSec_ - viewStart_) / windowSec()) * (float) ln.wave.getWidth();
            g.setColour (style::ink);
            g.drawLine (x, (float) ln.wave.getY(), x, (float) ln.wave.getBottom(), 1.0f);
        }

        if (headSec_ >= viewStart_ && headSec_ <= viewStart_ + windowSec())
        {
            const float x = (float) ln.wave.getX()
                          + (float) ((headSec_ - viewStart_) / windowSec()) * (float) ln.wave.getWidth();
            g.setColour (style::ink);
            g.drawLine (x, (float) ln.wave.getY(), x, (float) ln.wave.getBottom(), 2.0f);
        }
        paintMarkers (g, ln);
        g.restoreState();

        if (dropHover_ == ln.track)
        {
            g.setColour (style::ink);
            g.drawRect (ln.row.toFloat().reduced (3.0f), 2.0f);
        }
    }

    static void paintIo (juce::Graphics& g, juce::Rectangle<int> r, const juce::String& text)
    {
        g.setColour (style::ink);
        g.drawRect (r.toFloat(), 1.0f);
        g.drawFittedText (text, r.reduced (4, 0), juce::Justification::centredLeft, 1);
    }

    void paintGrid (juce::Graphics& g, juce::Rectangle<int> wave) const
    {
        const double step = stepSec();
        const double win = windowSec();
        if (step <= 0.0 || win <= 0.0 || wave.getWidth() <= 0)
            return;

        const double bar = quartersPerBar() * secPerBeat();
        double drawStep = step;
        if (drawStep / win * (double) wave.getWidth() < 3.0)
            drawStep = bar;
        if (! (drawStep > 0.0) || drawStep / win * (double) wave.getWidth() < 3.0)
            return;

        const double end = viewStart_ + win;
        const double first = std::ceil ((viewStart_ + 1.0e-9) / drawStep) * drawStep;
        int guard = 0;
        for (double t = first; t < end - 1.0e-9 && guard < 4000; t += drawStep, ++guard)
        {
            const double bars = t / bar;
            const bool onBar = std::abs (bars - std::round (bars)) < 1.0e-3
                            || std::abs (drawStep - step) > 1.0e-9;
            const float x = (float) wave.getX()
                          + (float) ((t - viewStart_) / win) * (float) wave.getWidth();
            g.setColour (onBar ? style::ink : style::faint);
            g.drawLine (x, (float) wave.getY(), x, (float) wave.getBottom(), 1.0f);
        }
    }

    InkMenuLook menuLook_;
    PanelKey bpmKey_ { "120 BPM" }, meterKey_ { "4/4" }, gridKey_ { "GRID 1/16" }, tripletKey_ { "TRIPLET" }, groupKey_ { "GROUP" };
    MeterBox meterBox_;
    juce::TextEditor editor_;

    juce::StringArray inputNames_;
    std::vector<TrackState> tracks_;
    std::vector<GroupState> groups_;
    std::vector<int> selected_;
    std::vector<float> clip_;
    int nextGroup_ = 1;
    int enlarged_ = -1;
    bool resizing_ = false;
    bool edgeCursor_ = false;
    int dropHover_ = -1;
    int resizeAbove_ = -1;
    int resizeBelow_ = -1;
    int resizeStartY_ = 0;
    int resizeStartAbove_ = 0;
    int resizeStartBelow_ = 0;
    int gridIndex_ = 7;
    bool triplet_ = false;
    int meterNum_ = 4;
    int meterDen_ = 4;

    int renameId_ = -1;
    RenameKind renameKind_ = RenameKind::none;
    bool editorReady_ = false;
    bool committing_ = false;

    double ips_ = 30.0;
    double viewStart_ = 0.0;
    double headSec_ = 0.0;
    double zoom_ = 1.0;
    double tapeSec_ = 2000.0;
    bool follow_ = true;

    bool hasSelection_ = false;
    int selTrack_ = 0;
    double selA_ = 0.0;
    double selB_ = 0.0;

    bool downOnWave_ = false;
    bool dragging_ = false;
    int dragTrack_ = 0;
    double dragAnchorSec_ = 0.0;
    bool scrubbing_ = false;
    bool headCursor_ = false;
    bool hoverLine_ = false;
    double hoverSec_ = 0.0;

    double bpm_ = 120.0;
    double bpmWheel_ = 0.0;
    std::vector<StretchTake> stretches_;
    int dragStretchTrack_ = -1;
    int dragMarker_ = -1;
    double dragMarkerDst_ = 0.0;
    bool markerCursor_ = false;
    bool enlargeArmed_ = false;
    int enlargedBefore_ = -1;

    mutable std::vector<float> peakMin_, peakMax_;
};


class LibraryDrawer : public juce::Component
{
public:
    static constexpr int kClosed = 28;
    static constexpr int kOpen = 308;
    static constexpr int kSlots = 16;

    std::function<void()> onToggle;
    std::function<void (const juce::File&)> onImportAudio;

    LibraryDrawer()
    {
        for (auto& row : knobs_)
            row.fill (0.5f);
    }

    bool isOpen() const noexcept { return open_; }

    void setLevels (const std::array<float, kSlots>& levels)
    {
        bool changed = false;
        for (int i = 0; i < kSlots; ++i)
        {
            if (std::abs (levels[(size_t) i] - levels_[(size_t) i]) > 0.0001f)
            {
                levels_[(size_t) i] = levels[(size_t) i];
                changed = true;
            }
        }
        if (changed && isVisible() && faceTrack_ >= 0)
            repaint();
    }

    void openFace (int track)
    {
        if (track < 0 || track >= kSlots)
            return;
        faceTrack_ = track;
        if (! open_)
        {
            open_ = true;
            if (onToggle)
                onToggle();
        }
        repaint();
    }

    void clearTrack (int track)
    {
        if (track < 0 || track >= kSlots)
            return;
        knobs_[(size_t) track].fill (0.5f);
        if (faceTrack_ == track)
            faceTrack_ = -1;
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        if (scroll_ > maxScroll())
            scroll_ = maxScroll();

        g.fillAll (style::paper);
        g.setColour (style::ink);
        g.drawRect (getLocalBounds().toFloat(), 1.0f);
        paintSpine (g, spineRect());
        if (! open_ || bodyRect().isEmpty())
            return;

        g.setFont (style::mono (12.0f, true));
        g.drawFittedText (heading(), titleRect(), juce::Justification::centredLeft, 1);

        static const char* tabNames[] = { "FILES", "VST", "EQ", "FX", "OPTIONS" };
        for (int i = 0; i < 5; ++i)
        {
            const auto r = tabCell (i);
            const bool on = tab_ == i;
            if (on)
            {
                g.setColour (style::ink);
                g.fillRect (r);
                g.setColour (style::paper);
            }
            else
            {
                g.setColour (style::ink);
                g.drawRect (r.toFloat(), 1.0f);
            }
            g.setFont (style::mono (10.0f, true));
            g.drawFittedText (tabNames[i], r.reduced (1, 0), juce::Justification::centred, 1);
        }

        if (faceTrack_ >= 0)
            paintFace (g);
        else if (tab_ == 0)
            paintFiles (g);
        else if (tab_ == 1)
        {
            const char* words[] = { "SANTOYI SF-1A" };
            paintWords (g, words, 1);
        }
        else if (tab_ == 2)
        {
            const char* words[] = { "EQEIGHT" };
            paintWords (g, words, 1);
        }
        else if (tab_ == 3)
        {
            const char* words[] = { "DISTORTION", "LP FILTER", "HP FILTER" };
            paintWords (g, words, 3);
        }
        else
        {
            g.setColour (style::ink);
            g.drawRect (listRect().toFloat(), 1.0f);
        }
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        knobDrag_ = -1;
        sfArmed_ = false;
        const auto p = e.getPosition();
        if (! open_ || spineRect().contains (p))
        {
            toggle();
            return;
        }

        for (int i = 0; i < 5; ++i)
        {
            if (tabCell (i).contains (p))
            {
                tab_ = i;
                faceTrack_ = -1;
                repaint();
                return;
            }
        }

        if (faceTrack_ >= 0)
        {
            knobDrag_ = knobAt (p);
            knobY_ = e.y;
            return;
        }

        if (tab_ == 0)
        {
            const int row = fileRowAt (p);
            if (row >= 0)
                activateFile (row);
            return;
        }

        if (tab_ == 1 && wordRow (0).contains (p) && listRect().contains (p))
            sfArmed_ = true;
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (knobDrag_ >= 0 && faceTrack_ >= 0)
        {
            const float dy = (float) (e.y - knobY_);
            knobY_ = e.y;
            auto& v = knobs_[(size_t) faceTrack_][(size_t) knobDrag_];
            v = juce::jlimit (0.0f, 1.0f, v + (-dy / 90.0f));
            repaint();
            return;
        }

        if (sfArmed_ && (float) e.getDistanceFromDragStart() > 4.0f)
        {
            sfArmed_ = false;
            beginSfDrag (e);
        }
    }

    void mouseUp (const juce::MouseEvent&) override
    {
        knobDrag_ = -1;
        sfArmed_ = false;
    }

    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails& wheel) override
    {
        if (! open_ || tab_ != 0 || faceTrack_ >= 0)
            return;
        const int next = juce::jlimit (0, maxScroll(),
                                        scroll_ - (int) std::lround ((double) wheel.deltaY * 36.0));
        if (next == scroll_)
            return;
        scroll_ = next;
        repaint();
    }

private:
    static constexpr int kRow = 22;
    static constexpr float kMinDb = -48.0f;
    static constexpr float kMaxDb = 6.0f;

    struct Place
    {
        const char* name;
        juce::File file;
    };

    void toggle()
    {
        open_ = ! open_;
        if (onToggle)
            onToggle();
        repaint();
    }

    void paintSpine (juce::Graphics& g, juce::Rectangle<int> spine) const
    {
        g.setColour (style::ink);
        g.drawRect (spine.toFloat(), 1.0f);
        g.setFont (style::mono (11.0f, true));
        g.saveState();
        g.addTransform (juce::AffineTransform::rotation (-juce::MathConstants<float>::halfPi,
                                                         (float) spine.getCentreX(),
                                                         (float) spine.getCentreY()));
        g.drawText ("LIBRARY",
                    spine.getCentreX() - 70, spine.getCentreY() - 10, 140, 20,
                    juce::Justification::centred, false);
        g.restoreState();
    }

    void paintFiles (juce::Graphics& g) const
    {
        const auto clip = listRect();
        g.saveState();
        g.reduceClipRegion (clip);
        g.setColour (style::ink);
        g.setFont (style::mono (12.0f));
        const int n = rowCount();
        for (int i = 0; i < n; ++i)
        {
            const auto r = fileRowRect (i);
            if (! r.intersects (clip))
                continue;
            g.drawRect (r.toFloat(), 1.0f);
            g.drawFittedText (fileRowName (i), r.reduced (6, 0), juce::Justification::centredLeft, 1);
        }
        g.restoreState();
    }

    void paintWords (juce::Graphics& g, const char* const* words, int count) const
    {
        const auto clip = listRect();
        g.setColour (style::ink);
        g.setFont (style::mono (12.0f));
        for (int i = 0; i < count; ++i)
        {
            const auto r = wordRow (i);
            if (! clip.intersects (r))
                continue;
            g.drawRect (r.toFloat(), 1.0f);
            g.drawFittedText (words[i], r.reduced (6, 0), juce::Justification::centredLeft, 1);
        }
    }

    void paintFace (juce::Graphics& g) const
    {
        auto c = listRect();
        g.setColour (style::ink);
        g.setFont (style::mono (12.0f, true));
        g.drawFittedText ("TRACK " + juce::String (faceTrack_ + 1), c.removeFromTop (20),
                          juce::Justification::centredLeft, 1);

        const auto knobs = knobRects();
        for (int i = 0; i < 4; ++i)
            paintKnob (g, knobs[(size_t) i], knobs_[(size_t) faceTrack_][(size_t) i]);

        g.setFont (style::mono (11.0f, true));
        g.drawFittedText ("MULTIMETER", meterWord(), juce::Justification::centredLeft, 1);

        const auto meter = meterColumn().toFloat();
        if (meter.getHeight() < 8.0f)
            return;

        g.setColour (style::paper);
        g.fillRect (meter);
        const float lv = levels_[(size_t) faceTrack_];
        if (lv > 0.0f)
        {
            const float db = juce::jmax (kMinDb, 20.0f * std::log10 (lv));
            const float n = juce::jlimit (0.0f, 1.0f, (db - kMinDb) / (kMaxDb - kMinDb));
            g.setColour (style::ink);
            g.fillRect (meter.withTop (meter.getBottom() - n * meter.getHeight()));
        }
        g.setColour (style::ink);
        g.drawRect (meter, 1.0f);

        g.setFont (style::mono (9.0f));
        const float marks[] = { 6.0f, 0.0f, -12.0f, -24.0f, -48.0f };
        const char* labels[] = { "+6", "0", "-12", "-24", "-48" };
        for (int i = 0; i < 5; ++i)
        {
            const float n = (marks[i] - kMinDb) / (kMaxDb - kMinDb);
            const float y = meter.getBottom() - n * meter.getHeight();
            g.drawLine (meter.getRight(), y, meter.getRight() + 4.0f, y, 1.0f);
            g.drawFittedText (labels[i],
                              juce::Rectangle<int> ((int) meter.getRight() + 6, (int) std::lround (y) - 6, 36, 12),
                              juce::Justification::centredLeft, 1);
        }
    }

    static void paintKnob (juce::Graphics& g, juce::Rectangle<int> r, float value)
    {
        const auto box = r.toFloat().reduced (4.0f, 2.0f);
        const float radius = juce::jmin (box.getWidth(), box.getHeight()) * 0.5f;
        if (radius < 4.0f)
            return;
        const auto c = box.getCentre();
        g.setColour (style::ink);
        g.drawEllipse (c.x - radius, c.y - radius, radius * 2.0f, radius * 2.0f, 1.0f);
        const float a = (120.0f + value * 300.0f) * juce::MathConstants<float>::pi / 180.0f;
        g.drawLine (c.x, c.y, c.x + std::cos (a) * radius, c.y + std::sin (a) * radius, 1.5f);
    }

    void beginSfDrag (const juce::MouseEvent& e)
    {
        auto* box = juce::DragAndDropContainer::findParentDragContainerFor (this);
        if (box == nullptr)
            return;

        juce::Image img (juce::Image::ARGB, 140, 24, true);
        juce::Graphics ig (img);
        ig.fillAll (style::paper);
        ig.setColour (style::ink);
        ig.drawRect (img.getBounds().toFloat().reduced (0.5f), 1.0f);
        ig.setFont (style::mono (12.0f, true));
        ig.drawFittedText ("SANTOYI SF-1A", img.getBounds().reduced (6, 0), juce::Justification::centredLeft, 1);
        box->startDragging (juce::var ("SF-1A"), this, juce::ScaledImage (img), false, nullptr, &e.source);
    }

    juce::Rectangle<int> spineRect() const
    {
        return { 0, 0, juce::jmin (kClosed, getWidth()), getHeight() };
    }

    juce::Rectangle<int> bodyRect() const
    {
        if (getWidth() <= kClosed)
            return {};
        return { kClosed, 0, getWidth() - kClosed, getHeight() };
    }

    juce::Rectangle<int> titleRect() const
    {
        return bodyRect().reduced (8, 6).removeFromTop (20);
    }

    juce::Rectangle<int> tabRect() const
    {
        auto b = bodyRect().reduced (8, 6);
        b.removeFromTop (20);
        b.removeFromTop (4);
        return b.removeFromTop (26);
    }

    juce::Rectangle<int> listRect() const
    {
        auto b = bodyRect().reduced (8, 6);
        b.removeFromTop (20);
        b.removeFromTop (4);
        b.removeFromTop (26);
        b.removeFromTop (4);
        return b;
    }

    juce::Rectangle<int> tabCell (int i) const
    {
        const auto tabs = tabRect();
        const int tw = juce::jmax (1, tabs.getWidth() / 5);
        const int x = tabs.getX() + i * tw;
        const int w = (i == 4) ? tabs.getRight() - x : tw;
        return { x, tabs.getY(), juce::jmax (1, w), tabs.getHeight() };
    }

    juce::Rectangle<int> wordRow (int i) const
    {
        const auto c = listRect();
        return { c.getX(), c.getY() + i * kRow, c.getWidth(), kRow };
    }

    std::array<juce::Rectangle<int>, 4> knobRects() const
    {
        auto row = listRect();
        row.removeFromTop (20);
        row = row.removeFromTop (56);
        std::array<juce::Rectangle<int>, 4> out;
        const int gap = 6;
        const int kw = juce::jmax (8, juce::jmin (54, (row.getWidth() - gap * 3) / 4));
        int x = row.getX();
        for (int i = 0; i < 4; ++i)
        {
            out[(size_t) i] = { x, row.getY(), kw, row.getHeight() };
            x += kw + gap;
        }
        return out;
    }

    juce::Rectangle<int> meterWord() const
    {
        auto c = listRect();
        c.removeFromTop (20 + 56 + 6);
        return c.removeFromTop (16);
    }

    juce::Rectangle<int> meterColumn() const
    {
        auto c = listRect();
        c.removeFromTop (20 + 56 + 6 + 16 + 4);
        return { c.getX(), c.getY(), 14, juce::jmax (0, c.getHeight()) };
    }

    int knobAt (juce::Point<int> p) const
    {
        if (faceTrack_ < 0)
            return -1;
        const auto knobs = knobRects();
        for (int i = 0; i < 4; ++i)
            if (knobs[(size_t) i].contains (p))
                return i;
        return -1;
    }

    juce::String heading() const
    {
        if (faceTrack_ >= 0)
            return "SANTOYI SF-1A";
        if (tab_ == 0)
        {
            if (atComputer_)
                return "COMPUTER";
            const auto name = folder_.getFileName();
            return name.isEmpty() ? juce::String ("DISK") : name;
        }
        static const char* names[] = { "FILES", "VST", "EQ", "FX", "OPTIONS" };
        return names[juce::jlimit (0, 4, tab_)];
    }

    std::vector<Place> placeList() const
    {
        using F = juce::File;
        return {
            { "HOME", F::getSpecialLocation (F::userHomeDirectory) },
            { "DESKTOP", F::getSpecialLocation (F::userDesktopDirectory) },
            { "DOCUMENTS", F::getSpecialLocation (F::userDocumentsDirectory) },
            { "MUSIC", F::getSpecialLocation (F::userMusicDirectory) },
            { "HARD DRIVES", F ("/Volumes") },
        };
    }

    int rowCount() const
    {
        if (atComputer_)
            return (int) placeList().size();
        return 1 + (int) kids_.size();
    }

    int maxScroll() const
    {
        const int extra = rowCount() * kRow - listRect().getHeight();
        return extra > 0 ? extra : 0;
    }

    juce::Rectangle<int> fileRowRect (int i) const
    {
        const auto c = listRect();
        return { c.getX(), c.getY() + i * kRow - scroll_, c.getWidth(), kRow };
    }

    juce::String fileRowName (int i) const
    {
        if (atComputer_)
        {
            const auto places = placeList();
            if (i >= 0 && i < (int) places.size())
                return places[(size_t) i].name;
            return {};
        }
        if (i == 0)
            return "UP";
        const int k = i - 1;
        if (k >= 0 && k < (int) kids_.size())
            return kids_[(size_t) k].getFileName();
        return {};
    }

    int fileRowAt (juce::Point<int> p) const
    {
        const auto clip = listRect();
        if (! clip.contains (p))
            return -1;
        const int i = (p.y - clip.getY() + scroll_) / kRow;
        if (i < 0 || i >= rowCount())
            return -1;
        return i;
    }

    void activateFile (int i)
    {
        if (atComputer_)
        {
            const auto places = placeList();
            if (i >= 0 && i < (int) places.size())
                loadFolder (places[(size_t) i].file);
            return;
        }
        if (i == 0)
        {
            goUp();
            return;
        }
        const int k = i - 1;
        if (k < 0 || k >= (int) kids_.size())
            return;
        const auto& child = kids_[(size_t) k];
        if (child.isDirectory())
            loadFolder (child);
        else if (onImportAudio)
            onImportAudio (child);
    }

    void showComputer()
    {
        atComputer_ = true;
        folder_ = juce::File();
        kids_.clear();
        scroll_ = 0;
        repaint();
    }

    void loadFolder (const juce::File& f)
    {
        atComputer_ = false;
        folder_ = f;
        kids_.clear();
        scroll_ = 0;
        std::vector<juce::File> dirs, files;
        for (const auto& c : f.findChildFiles (juce::File::findDirectories, false))
        {
            if (c.getFileName().startsWithChar ('.'))
                continue;
            dirs.push_back (c);
        }
        for (const auto& c : f.findChildFiles (juce::File::findFiles, false))
        {
            if (isImportableAudio (c))
                files.push_back (c);
        }
        const auto byName = [] (const juce::File& a, const juce::File& b)
        {
            return a.getFileName().compareIgnoreCase (b.getFileName()) < 0;
        };
        std::sort (dirs.begin(), dirs.end(), byName);
        std::sort (files.begin(), files.end(), byName);
        kids_.reserve (dirs.size() + files.size());
        kids_.insert (kids_.end(), dirs.begin(), dirs.end());
        kids_.insert (kids_.end(), files.begin(), files.end());
        repaint();
    }

    static bool isVideoExtension (juce::String ext)
    {
        ext = ext.toLowerCase();
        if (ext.startsWithChar ('.'))
            ext = ext.substring (1);
        static const char* video[] = { "mov", "m4v", "3gp", "3g2", "avi", "mkv", "mpg", "mpeg", "qt" };
        for (auto* v : video)
            if (ext == v)
                return true;
        return false;
    }

    static const juce::StringArray& audioExtensions()
    {
        static const juce::StringArray list = []
        {
            juce::AudioFormatManager formats;
            formats.registerBasicFormats();
            juce::StringArray out;
            for (auto part : juce::StringArray::fromTokens (formats.getWildcardForAllFormats(), ";", {}))
            {
                part = part.trim().toLowerCase();
                if (! part.startsWith ("*."))
                    continue;
                part = part.substring (1);
                if (isVideoExtension (part))
                    continue;
                if (! out.contains (part))
                    out.add (part);
            }
            return out;
        }();
        return list;
    }

    static bool isImportableAudio (const juce::File& f)
    {
        if (! f.existsAsFile() || f.getFileName().startsWithChar ('.'))
            return false;
        const auto ext = f.getFileExtension().toLowerCase();
        return ext.isNotEmpty() && audioExtensions().contains (ext);
    }

    void goUp()
    {
        if (atComputer_)
            return;
        for (const auto& p : placeList())
        {
            if (folder_ == p.file)
            {
                showComputer();
                return;
            }
        }
        const auto parent = folder_.getParentDirectory();
        if (! parent.exists() || parent == folder_)
            showComputer();
        else
            loadFolder (parent);
    }

    bool open_ = false;
    int tab_ = 0;
    int faceTrack_ = -1;
    int scroll_ = 0;
    int knobDrag_ = -1;
    int knobY_ = 0;
    bool sfArmed_ = false;
    bool atComputer_ = true;
    juce::File folder_;
    std::vector<juce::File> kids_;
    std::array<std::array<float, 4>, kSlots> knobs_ {};
    std::array<float, kSlots> levels_ {};
};

class MixerBridge : public juce::Component
{
public:
    static constexpr int kChannels = 16;
    std::function<void (int track, float gain)> onGain;

    MixerBridge()
    {
        gain_.fill (1.0f);
    }

    void setLevels (const std::array<float, kChannels>& levels)
    {
        bool changed = false;
        for (int i = 0; i < kChannels; ++i)
        {
            if (std::abs (levels[(size_t) i] - level_[(size_t) i]) > 0.0001f)
            {
                level_[(size_t) i] = levels[(size_t) i];
                changed = true;
            }
        }
        if (changed && isVisible())
            repaint();
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (style::ink);
        g.drawRect (getLocalBounds().toFloat(), 1.0f);
        g.setFont (style::mono (12.0f, true));
        g.drawText ("MIXER    16 CHANNELS    DB", 10, 4, getWidth() - 20, 16, juce::Justification::centredLeft);

        for (int i = 0; i < kChannels; ++i)
        {
            const auto col = column (i);
            g.setColour (style::ink);
            g.drawRect (col.toFloat(), 1.0f);
            g.setFont (style::mono (11.0f));
            g.drawText (juce::String (i + 1), col.withHeight (16), juce::Justification::centred);

            const auto meter = meterWell (i).toFloat();
            g.setColour (style::paper);
            g.fillRect (meter);
            const float lv = level_[(size_t) i];
            if (lv > 0.0f)
            {
                const float db = juce::jmax (kMinDb, 20.0f * std::log10 (lv));
                const float n = juce::jlimit (0.0f, 1.0f, (db - kMinDb) / (kMaxDb - kMinDb));
                g.setColour (style::ink);
                g.fillRect (meter.withTop (meter.getBottom() - n * meter.getHeight()));
            }
            g.setColour (style::ink);
            g.drawRect (meter, 1.0f);

            const auto well = faderWell (i).toFloat();
            const float norm = std::sqrt (juce::jlimit (0.0f, 1.0f, gain_[(size_t) i]));
            const float travel = juce::jmax (1.0f, well.getHeight() - (float) kCap);
            const float capY = well.getY() + (1.0f - norm) * travel;
            g.setColour (style::paper);
            g.fillRect (well);
            g.setColour (style::ink);
            g.drawRect (well, 1.0f);
            g.drawVerticalLine ((int) well.getCentreX(), well.getY() + 1.0f, well.getBottom() - 1.0f);

            auto cap = juce::Rectangle<float> (well.getX() - 2.0f, capY, well.getWidth() + 4.0f, (float) kCap);
            g.fillRect (cap);
            g.setColour (style::paper);
            g.drawHorizontalLine ((int) cap.getCentreY(), cap.getX() + 4.0f, cap.getRight() - 4.0f);
            paintScale (g, i);
        }
    }

    void mouseMove (const juce::MouseEvent& e) override
    {
        if (drag_ < 0)
            setMouseCursor (faderAt (e.getPosition()) >= 0
                                ? juce::MouseCursor::UpDownResizeCursor
                                : juce::MouseCursor::NormalCursor);
    }

    void mouseExit (const juce::MouseEvent&) override
    {
        if (drag_ < 0)
            setMouseCursor (juce::MouseCursor::NormalCursor);
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        const int i = faderAt (e.getPosition());
        if (i < 0)
            return;
        drag_ = i;
        setMouseCursor (juce::MouseCursor::UpDownResizeCursor);
        setGainFromY (i, e.y);
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (drag_ >= 0)
            setGainFromY (drag_, e.y);
    }

    void mouseUp (const juce::MouseEvent& e) override
    {
        drag_ = -1;
        setMouseCursor (faderAt (e.getPosition()) >= 0
                            ? juce::MouseCursor::UpDownResizeCursor
                            : juce::MouseCursor::NormalCursor);
    }

private:
    static constexpr float kMinDb = -48.0f;
    static constexpr float kMaxDb = 6.0f;
    static constexpr int kCap = 22;

    std::array<float, kChannels> gain_ {};
    std::array<float, kChannels> level_ {};
    int drag_ = -1;

    juce::Rectangle<int> column (int i) const
    {
        auto row = getLocalBounds().reduced (8, 6);
        row.removeFromTop (18);
        const int gap = 4;
        const int w = juce::jmax (8, (row.getWidth() - gap * (kChannels - 1)) / kChannels);
        return { row.getX() + i * (w + gap), row.getY(), w, row.getHeight() };
    }

    static int scaleWidth (int bodyW)
    {
        const int after = bodyW - 12;
        if (after < 36)
            return 0;
        return juce::jmin (36, after / 2);
    }

    juce::Rectangle<int> stripBody (int i) const
    {
        auto body = column (i);
        body.removeFromTop (16);
        return body.reduced (3, 6);
    }

    juce::Rectangle<int> meterWell (int i) const
    {
        const auto body = stripBody (i);
        return { body.getX(), body.getY(), juce::jmin (8, body.getWidth()), body.getHeight() };
    }

    juce::Rectangle<int> scaleGutter (int i) const
    {
        const auto body = stripBody (i);
        const int sw = scaleWidth (body.getWidth());
        if (sw <= 0)
            return {};
        return { body.getRight() - sw, body.getY(), sw, body.getHeight() };
    }

    juce::Rectangle<int> faderWell (int i) const
    {
        auto body = stripBody (i);
        const int sw = scaleWidth (body.getWidth());
        body.removeFromLeft (12);
        if (sw > 0)
            body.removeFromRight (sw + 2);
        return body;
    }

    void paintScale (juce::Graphics& g, int i) const
    {
        const auto gutter = scaleGutter (i);
        if (gutter.getWidth() < 8)
            return;

        const auto well = faderWell (i).toFloat();
        const float travel = juce::jmax (1.0f, well.getHeight() - (float) kCap);
        const float capHalf = (float) kCap * 0.5f;
        struct Tick { float norm; const char* text; };
        const Tick ticks[] = {
            { 1.0f, "0" },
            { std::pow (10.0f, -6.0f / 40.0f), "-6" },
            { std::pow (10.0f, -12.0f / 40.0f), "-12" },
            { std::pow (10.0f, -24.0f / 40.0f), "-24" },
            { std::pow (10.0f, -48.0f / 40.0f), "-48" },
            { 0.0f, "-INF" },
        };

        g.setColour (style::ink);
        g.setFont (style::mono (9.0f));
        float lastY = -1000.0f;
        const float infY = well.getY() + travel + capHalf;
        for (const auto& tick : ticks)
        {
            const float y = well.getY() + (1.0f - tick.norm) * travel + capHalf;
            const bool end = tick.norm <= 0.0f || tick.norm >= 1.0f;
            if (! end && (std::abs (y - lastY) < 11.0f || std::abs (y - infY) < 11.0f))
                continue;
            g.drawLine ((float) gutter.getX(), y, (float) gutter.getX() + 3.0f, y, 1.0f);
            g.drawFittedText (tick.text,
                              juce::Rectangle<int> (gutter.getX() + 4, (int) std::lround (y) - 6,
                                                    juce::jmax (1, gutter.getWidth() - 4), 12),
                              juce::Justification::centredLeft, 1);
            lastY = y;
        }
    }

    int faderAt (juce::Point<int> p) const
    {
        for (int i = 0; i < kChannels; ++i)
            if (faderWell (i).expanded (2, 0).contains (p) || scaleGutter (i).contains (p))
                return i;
        return -1;
    }

    void setGainFromY (int i, int y)
    {
        const auto f = faderWell (i);
        const float travel = (float) juce::jmax (1, f.getHeight() - kCap);
        const float norm = juce::jlimit (0.0f, 1.0f,
                                          1.0f - ((float) y - (float) f.getY() - kCap * 0.5f) / travel);
        const float g = norm * norm;
        if (std::abs (g - gain_[(size_t) i]) < 1.0e-6f)
            return;
        gain_[(size_t) i] = g;
        if (onGain)
            onGain (i, g);
        repaint();
    }
};

} // namespace santoyi
