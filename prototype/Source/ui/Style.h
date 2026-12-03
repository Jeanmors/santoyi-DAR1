// Santoyi DAR — scaffold style. Blueprint only: ink lines on plain paper,
// one weight of grey for fills. No gradients, no images, no decorative fonts.
// Luis's hand-drawn artwork replaces all of this later.
#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

namespace santoyi::style
{
inline const juce::Colour paper   { 0xfff7f6f2 };
inline const juce::Colour ink     { 0xff1c1c1c };
inline const juce::Colour faint   { 0xffb8b6b0 }; // construction lines
inline const juce::Colour fill    { 0xffdedcd6 }; // tape pack / lit areas

inline juce::Font mono (float size, bool bold = false)
{
    return juce::Font (juce::FontOptions (juce::Font::getDefaultMonospacedFontName(), size,
                                          bold ? juce::Font::bold : juce::Font::plain));
}
}
