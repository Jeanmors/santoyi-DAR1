// Santoyi DAR — scaffold drawings of the machine, all in juce::Graphics:
//   DeckView     : the transport deck, drawn to scale in inches
//   MeterBridge  : 16 track meters
//   CounterView  : tape counter / status readout
#pragma once

#include "core/TapeTransport.h"
#include "ui/Style.h"

#include <array>

namespace santoyi
{

constexpr int kTracks = 16;

class DeckView : public juce::Component
{
public:
    void update (const TapeTransport& t, const std::array<bool, kTracks>& armed);
    void paint (juce::Graphics&) override;

private:
    TapeTransport t_;
    std::array<bool, kTracks> armed_ {};
};

class MeterBridge : public juce::Component
{
public:
    // levels: linear peak values, already ballistically smoothed by the caller
    void update (const std::array<float, kTracks>& levels, const std::array<bool, kTracks>& armed,
                 bool recording);
    void paint (juce::Graphics&) override;

    // Where the arm key for track i should sit (local coords).
    juce::Rectangle<int> armKeyBounds (int track) const;

    static constexpr float kMinDb = -48.0f;
    static constexpr float kMaxDb = 6.0f;

private:
    juce::Rectangle<float> meterRect (int track) const;
    std::array<float, kTracks> levels_ {};
    std::array<bool, kTracks> armed_ {};
    bool recording_ = false;
};

class CounterView : public juce::Component
{
public:
    void update (const TapeTransport& t, const juce::String& message);
    void paint (juce::Graphics&) override;

private:
    TapeTransport t_;
    juce::String message_;
};

} // namespace santoyi
