// A plain rectangular key: outline when off, solid ink when lit.
#pragma once

#include "ui/Style.h"

#include <functional>

namespace santoyi
{

class PanelKey : public juce::Component
{
public:
    explicit PanelKey (juce::String label) : label_ (std::move (label)) {}

    std::function<void()> onPress;

    void setLit (bool lit)                { if (lit != lit_) { lit_ = lit; repaint(); } }
    bool isLit() const noexcept           { return lit_; }
    void setLabel (const juce::String& s) { if (s != label_) { label_ = s; repaint(); } }
    void setLitColour (juce::Colour c)    { litColour_ = c; }

    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds().toFloat().reduced (0.5f);
        if (lit_) { g.setColour (litColour_); g.fillRect (r); }
        g.setColour (style::ink);
        g.drawRect (r, down_ ? 2.0f : 1.0f);
        g.setColour (lit_ ? style::paper : style::ink);
        g.setFont (style::mono (juce::jmin (14.0f, getHeight() * 0.42f)));
        g.drawFittedText (label_, getLocalBounds().reduced (3), juce::Justification::centred, 2);
    }

    void mouseDown (const juce::MouseEvent&) override { down_ = true; repaint(); }
    void mouseUp (const juce::MouseEvent& e) override
    {
        down_ = false; repaint();
        if (getLocalBounds().contains (e.getPosition()) && onPress) onPress();
    }

private:
    juce::String label_;
    juce::Colour litColour_ { style::ink };
    bool lit_ = false, down_ = false;
};

} // namespace santoyi
