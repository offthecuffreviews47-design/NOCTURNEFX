#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
    const juce::Colour background  = juce::Colour::fromRGB (17, 19, 21);
    const juce::Colour panel       = juce::Colour::fromRGB (29, 32, 34);
    const juce::Colour panelEdge   = juce::Colour::fromRGB (65, 69, 70);
    const juce::Colour amber       = juce::Colour::fromRGB (222, 139, 55);
    const juce::Colour muted       = juce::Colour::fromRGB (139, 145, 143);
    const juce::Colour bright      = juce::Colour::fromRGB (225, 224, 214);

    constexpr std::array<const char*, 12> parameterIDs {
        "drive", "tone",
        "chorusRate", "chorusDepth", "chorusMix",
        "delayTime", "delayFeedback", "delayMix",
        "reverbSize", "reverbDamping", "reverbMix",
        "output"
    };

    constexpr std::array<const char*, 12> parameterNames {
        "DRIVE", "TONE",
        "RATE", "DEPTH", "MIX",
        "TIME", "FEEDBACK", "MIX",
        "SIZE", "DAMPING", "MIX",
        "OUTPUT"
    };
}

NocturneLookAndFeel::NocturneLookAndFeel()
{
    setColour (juce::Slider::textBoxTextColourId, bright);
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour::fromRGB (20, 22, 23));
    setColour (juce::Slider::textBoxOutlineColourId, panelEdge);
    setColour (juce::Label::textColourId, muted);
}

void NocturneLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                             float sliderPos, float rotaryStartAngle,
                                             float rotaryEndAngle, juce::Slider&)
{
    const auto diameter = juce::jmin (width, height) - 12.0f;
    const auto radius = diameter * 0.5f;
    const auto centreX = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const auto centreY = static_cast<float> (y) + radius + 5.0f;
    const auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // Subtle shadow and machined outer ring.
    g.setColour (juce::Colours::black.withAlpha (0.55f));
    g.fillEllipse (centreX - radius + 1.5f, centreY - radius + 3.0f,
                   diameter, diameter);
    g.setColour (juce::Colour::fromRGB (83, 87, 87));
    g.fillEllipse (centreX - radius, centreY - radius, diameter, diameter);
    g.setColour (juce::Colour::fromRGB (38, 41, 42));
    g.fillEllipse (centreX - radius + 3.0f, centreY - radius + 3.0f,
                   diameter - 6.0f, diameter - 6.0f);

    const auto innerRadius = radius - 8.0f;
    g.setColour (juce::Colour::fromRGB (52, 56, 57));
    g.drawEllipse (centreX - innerRadius, centreY - innerRadius,
                   innerRadius * 2.0f, innerRadius * 2.0f, 1.0f);

    juce::Path track;
    track.addCentredArc (centreX, centreY, radius - 2.0f, radius - 2.0f,
                         0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour (juce::Colour::fromRGB (75, 77, 75));
    g.strokePath (track, juce::PathStrokeType (3.0f, juce::PathStrokeType::curved,
                                               juce::PathStrokeType::rounded));

    juce::Path valueArc;
    valueArc.addCentredArc (centreX, centreY, radius - 2.0f, radius - 2.0f,
                            0.0f, rotaryStartAngle, angle, true);
    g.setColour (amber);
    g.strokePath (valueArc, juce::PathStrokeType (3.2f, juce::PathStrokeType::curved,
                                                  juce::PathStrokeType::rounded));

    // Pointer.
    juce::Path pointer;
    pointer.addRoundedRectangle (-1.6f, -innerRadius + 7.0f, 3.2f, 13.0f, 1.5f);
    g.setColour (bright);
    g.fillPath (pointer, juce::AffineTransform::rotation (angle).translated (centreX, centreY));

    g.setColour (juce::Colour::fromRGB (18, 20, 21));
    g.fillEllipse (centreX - 4.0f, centreY - 4.0f, 8.0f, 8.0f);
}

NOCTURNEFXAudioProcessorEditor::NOCTURNEFXAudioProcessorEditor (NOCTURNEFXAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&nocturneLookAndFeel);
    setSize (1000, 590);

    for (int i = 0; i < parameterCount; ++i)
    {
        sliders[static_cast<size_t> (i)] = std::make_unique<juce::Slider>();
        auto& slider = *sliders[static_cast<size_t> (i)];
        slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 68, 20);
        slider.setColour (juce::Slider::textBoxTextColourId, bright);
        slider.setNumDecimalPlacesToDisplay (i == 5 || i == 11 ? 0 : 2);
        addAndMakeVisible (slider);

        labels[static_cast<size_t> (i)] = std::make_unique<juce::Label>();
        auto& label = *labels[static_cast<size_t> (i)];
        label.setText (parameterNames[static_cast<size_t> (i)], juce::dontSendNotification);
        label.setJustificationType (juce::Justification::centred);
        label.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
        label.setColour (juce::Label::textColourId, muted);
        addAndMakeVisible (label);

        attachments[static_cast<size_t> (i)] =
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>
                (audioProcessor.parameters, parameterIDs[static_cast<size_t> (i)], slider);
    }
}

void NOCTURNEFXAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (background);

    // Fine inset border and top hardware fascia.
    g.setColour (juce::Colour::fromRGB (43, 46, 47));
    g.drawRect (getLocalBounds().reduced (1), 1);
    g.setColour (juce::Colour::fromRGB (24, 27, 28));
    g.fillRoundedRectangle (18.0f, 16.0f, 964.0f, 82.0f, 7.0f);

    g.setColour (amber);
    g.fillRoundedRectangle (31.0f, 31.0f, 4.0f, 48.0f, 2.0f);
    g.setColour (bright);
    g.setFont (juce::Font (juce::FontOptions (27.0f, juce::Font::bold)));
    g.drawText ("NOCTURNE", 48, 25, 280, 34, juce::Justification::left);
    g.setColour (amber);
    g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    g.drawText ("F X", 50, 62, 60, 18, juce::Justification::left);
    g.setColour (muted);
    g.setFont (juce::Font (juce::FontOptions (10.0f)));
    g.drawText ("POST-PUNK ATMOSPHERE PROCESSOR     /     ANALOG-INSPIRED SIGNAL PATH",
                300, 43, 650, 24, juce::Justification::centredRight);

    const std::array<juce::String, 4> titles { "01  /  PREAMP", "02  /  CHORUS",
                                               "03  /  ECHO", "04  /  SPACE" };
    const int margin = 24;
    const int gap = 14;
    const int cardWidth = (getWidth() - margin * 2 - gap * 3) / 4;
    const int top = 119;
    const int cardHeight = 342;

    for (int i = 0; i < 4; ++i)
    {
        const auto x = margin + i * (cardWidth + gap);
        const juce::Rectangle<float> card (static_cast<float> (x), static_cast<float> (top),
                                           static_cast<float> (cardWidth), static_cast<float> (cardHeight));
        g.setColour (panel);
        g.fillRoundedRectangle (card, 7.0f);
        g.setColour (panelEdge);
        g.drawRoundedRectangle (card, 7.0f, 1.0f);
        g.setColour (amber);
        g.fillRoundedRectangle (card.getX() + 14.0f, card.getY() + 17.0f, 3.0f, 19.0f, 1.5f);
        g.setColour (bright);
        g.setFont (juce::Font (juce::FontOptions (13.0f, juce::Font::bold)));
        g.drawText (titles[static_cast<size_t> (i)],
                    x + 25, top + 14, cardWidth - 38, 25, juce::Justification::left);
        g.setColour (juce::Colour::fromRGB (54, 58, 58));
        g.drawLine (static_cast<float> (x + 14), static_cast<float> (top + 51),
                    static_cast<float> (x + cardWidth - 14), static_cast<float> (top + 51), 1.0f);
        g.setColour (muted);
        g.setFont (juce::Font (juce::FontOptions (9.0f)));
        const std::array<juce::String, 4> subtitles {
            "SATURATION  /  TONE", "MODULATION  /  WIDTH",
            "REPEATS  /  TIME", "AMBIENCE  /  DECAY"
        };
        g.drawText (subtitles[static_cast<size_t> (i)],
                    x + 14, top + cardHeight - 31, cardWidth - 28, 15,
                    juce::Justification::centred);
    }

    // Master output strip.
    g.setColour (juce::Colour::fromRGB (24, 27, 28));
    g.fillRoundedRectangle (24.0f, 477.0f, static_cast<float> (getWidth() - 48), 91.0f, 7.0f);
    g.setColour (panelEdge);
    g.drawRoundedRectangle (24.0f, 477.0f, static_cast<float> (getWidth() - 48), 91.0f, 7.0f, 1.0f);
    g.setColour (amber);
    g.fillRoundedRectangle (39.0f, 493.0f, 3.0f, 56.0f, 1.5f);
    g.setColour (bright);
    g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    g.drawText ("MASTER OUTPUT", 53, 493, 170, 20, juce::Justification::left);
    g.setColour (muted);
    g.setFont (juce::Font (juce::FontOptions (9.0f)));
    g.drawText ("FINAL LEVEL", 53, 515, 150, 18, juce::Justification::left);
    g.setColour (amber);
    g.fillEllipse (getWidth() - 45.0f, 508.0f, 7.0f, 7.0f);
    g.setColour (muted);
    g.setFont (juce::Font (juce::FontOptions (9.0f)));
    g.drawText ("V  0.1  /  INTEL", getWidth() - 190, 503, 130, 18,
                juce::Justification::centredRight);
}

void NOCTURNEFXAudioProcessorEditor::resized()
{
    const int margin = 24;
    const int gap = 14;
    const int cardWidth = (getWidth() - margin * 2 - gap * 3) / 4;
    const int top = 119;
    const std::array<int, 4> counts { 2, 3, 3, 3 };
    const std::array<int, 4> starts { 0, 2, 5, 8 };

    for (int module = 0; module < 4; ++module)
    {
        const int x = margin + module * (cardWidth + gap);
        const int count = counts[static_cast<size_t> (module)];
        const int cellWidth = (cardWidth - 24) / count;
        for (int j = 0; j < count; ++j)
        {
            const int index = starts[static_cast<size_t> (module)] + j;
            const int centre = x + 12 + j * cellWidth + cellWidth / 2;
            labels[static_cast<size_t> (index)]->setBounds (centre - 42, top + 105, 84, 20);
            sliders[static_cast<size_t> (index)]->setBounds (centre - 43, top + 128, 86, 125);
        }
    }

    labels[11]->setBounds (getWidth() - 185, 486, 82, 18);
    sliders[11]->setBounds (getWidth() - 185, 500, 82, 66);
}
