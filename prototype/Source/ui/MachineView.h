// Santoyi DAR — scaffold drawings of the machine, all in juce::Graphics:
//   DeckView     : the transport deck, drawn to scale in inches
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
