#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
    const juce::Colour background  = juce::Colour::fromRGB (17, 19, 21);
    const juce::Colour panel       = juce::Colour::fromRGB (29, 32, 34);
    const juce::Colour panelEdge   = juce::Colour::fromRGB (65, 69, 70);
    const juce::Colour violet      = juce::Colour::fromRGB (174, 112, 255);
    const juce::Colour violetDim   = juce::Colour::fromRGB (91, 57, 145);
    const juce::Colour violetDeep  = juce::Colour::fromRGB (45, 31, 67);
    const juce::Colour muted       = juce::Colour::fromRGB (139, 145, 143);
    const juce::Colour bright      = juce::Colour::fromRGB (225, 224, 214);

    constexpr std::array<const char*, 20> parameterIDs {
        "drive", "tone",
        "chorusRate", "chorusDepth", "chorusMix",
        "delayTime", "delayFeedback", "delayMix", "tapeSaturation", "tapeWow", "tapeFlutter",
        "reverbSize", "reverbDamping", "reverbMix",
        "output",
        "synthTune", "synthShape", "synthRate", "synthDepth", "synthMix"
    };

    constexpr std::array<const char*, 20> parameterNames {
        "DRIVE", "TONE",
        "RATE", "DEPTH", "MIX",
        "TIME", "FEEDBACK", "MIX", "SATURATION", "WOW", "FLUTTER",
        "SIZE", "DAMPING", "MIX",
        "OUTPUT",
        "TUNE", "SHAPE", "LFO RATE", "LFO DEPTH", "MIX"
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
    const float diameter = static_cast<float> (juce::jmin (width, height)) - 14.0f;
    const float radius = diameter * 0.5f;
    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float cy = static_cast<float> (y) + radius + 6.0f;
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    // Machined chassis, recessed shadow, and layered bevels.
    g.setColour (juce::Colours::black.withAlpha (0.72f));
    g.fillEllipse (cx - radius, cy - radius + 4.0f, diameter, diameter);
    g.setColour (juce::Colour::fromRGB (10, 11, 16));
    g.fillEllipse (cx - radius - 2.0f, cy - radius - 2.0f, diameter + 4.0f, diameter + 4.0f);
    juce::ColourGradient outer (juce::Colour::fromRGB (119, 111, 139), cx - radius, cy - radius,
                                juce::Colour::fromRGB (25, 23, 34), cx + radius, cy + radius, false);
    g.setGradientFill (outer);
    g.fillEllipse (cx - radius, cy - radius, diameter, diameter);

    const float faceR = radius - 5.0f;
    juce::ColourGradient face (juce::Colour::fromRGB (91, 83, 112), cx - faceR * 0.72f, cy - faceR,
                               juce::Colour::fromRGB (18, 19, 27), cx + faceR * 0.8f, cy + faceR, false);
    g.setGradientFill (face);
    g.fillEllipse (cx - faceR, cy - faceR, faceR * 2.0f, faceR * 2.0f);

    // Raised inner bevel: a second machined rim and a soft upper-left specular arc.
    g.setColour (juce::Colour::fromRGB (177, 164, 199).withAlpha (0.34f));
    g.drawEllipse (cx - faceR + 1.2f, cy - faceR + 1.2f,
                   faceR * 2.0f - 2.4f, faceR * 2.0f - 2.4f, 1.1f);
    juce::Path glint;
    glint.addCentredArc (cx - 1.0f, cy - 1.0f, faceR - 2.0f, faceR - 2.0f,
                         juce::degreesToRadians (-42.0f),
                         juce::degreesToRadians (205.0f),
                         juce::degreesToRadians (278.0f), true);
    g.setColour (juce::Colours::white.withAlpha (0.16f));
    g.strokePath (glint, juce::PathStrokeType (2.2f));

    // Fine machined radial index marks.
    for (int i = 0; i <= 30; ++i)
    {
        const float a = rotaryStartAngle + (rotaryEndAngle - rotaryStartAngle) * (static_cast<float> (i) / 30.0f);
        const float inner = radius + 1.0f;
        const float outerR = radius + (i % 5 == 0 ? 7.0f : 4.0f);
        const juce::Point<float> p1 (cx + std::cos (a) * inner, cy + std::sin (a) * inner);
        const juce::Point<float> p2 (cx + std::cos (a) * outerR, cy + std::sin (a) * outerR);
        g.setColour (i <= static_cast<int> (sliderPos * 30.0f)
                         ? violet.withAlpha (i % 5 == 0 ? 0.95f : 0.55f)
                         : juce::Colour::fromRGB (82, 78, 94).withAlpha (0.65f));
        g.drawLine (p1.x, p1.y, p2.x, p2.y, i % 5 == 0 ? 1.5f : 0.8f);
    }

    juce::Path track;
    track.addCentredArc (cx, cy, radius + 10.0f, radius + 10.0f, 0.0f,
                         rotaryStartAngle, rotaryEndAngle, true);
    g.setColour (juce::Colour::fromRGB (65, 61, 76));
    g.strokePath (track, juce::PathStrokeType (2.0f));
    juce::Path active;
    active.addCentredArc (cx, cy, radius + 10.0f, radius + 10.0f, 0.0f,
                          rotaryStartAngle, angle, true);
    g.setColour (violet.withAlpha (0.18f));
    g.strokePath (active, juce::PathStrokeType (8.0f));
    g.setColour (violet);
    g.strokePath (active, juce::PathStrokeType (2.4f));

    // Raised pointer insert with a bright leading edge.
    juce::Path pointer;
    pointer.addRoundedRectangle (-2.0f, -faceR + 8.0f, 4.0f, faceR * 0.43f, 1.8f);
    const auto transform = juce::AffineTransform::rotation (angle).translated (cx, cy);
    g.setColour (juce::Colour::fromRGB (8, 8, 12));
    g.fillPath (pointer, transform.translated (1.2f, 1.6f));
    g.setColour (juce::Colour::fromRGB (236, 220, 255));
    g.fillPath (pointer, transform);
    g.setColour (violet.withAlpha (0.65f));
    g.drawLine (cx - 0.5f, cy - faceR + 10.0f, cx + 0.5f, cy - faceR + 22.0f, 1.0f);

    // Small central fastener and specular highlight.
    g.setColour (juce::Colour::fromRGB (13, 14, 20));
    g.fillEllipse (cx - 5.0f, cy - 5.0f, 10.0f, 10.0f);
    g.setColour (juce::Colour::fromRGB (128, 119, 145));
    g.drawEllipse (cx - 5.0f, cy - 5.0f, 10.0f, 10.0f, 1.0f);
    g.setColour (juce::Colours::white.withAlpha (0.12f));
    g.drawLine (cx - faceR * 0.52f, cy - faceR * 0.60f,
                cx + faceR * 0.06f, cy - faceR * 0.84f, 1.0f);
}
NOCTURNEFXAudioProcessorEditor::NOCTURNEFXAudioProcessorEditor (NOCTURNEFXAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&nocturneLookAndFeel);
    presetFolder = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                       .getChildFile ("NOCTURNE FX").getChildFile ("Presets");
    presetFolder.createDirectory();
    refreshPresetList();
    presetSelector.onChange = [this]
    {
        if (changingPresetList) return;
        const int id = presetSelector.getSelectedId();
        if (id >= 1 && id <= 8) loadFactoryPreset (id - 1);
        else if (id >= 1000)
        {
            juce::Array<juce::File> files;
            presetFolder.findChildFiles (files, juce::File::findFiles, false, "*.xml");
            files.sort();
            const int index = id - 1000;
            if (juce::isPositiveAndBelow (index, files.size()))
            {
                auto xml = juce::XmlDocument::parse (files.getReference (index));
                if (xml != nullptr)
                    audioProcessor.parameters.replaceState (juce::ValueTree::fromXml (*xml));
            }
        }
    };
    savePresetButton.onClick = [this] { saveUserPreset(); };
    addAndMakeVisible (presetSelector);
    addAndMakeVisible (savePresetButton);

    for (int i = 0; i < parameterCount; ++i)
    {
        sliders[static_cast<size_t> (i)] = std::make_unique<juce::Slider>();
        auto& slider = *sliders[static_cast<size_t> (i)];
        slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 68, 20);
        slider.setColour (juce::Slider::textBoxTextColourId, bright);
        slider.setNumDecimalPlacesToDisplay (i == 5 || i == 11 || i == 15 ? 0 : 2);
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

    const std::array<const char*, 4> bypassIDs {
        "preampBypass", "chorusBypass", "delayBypass", "spaceBypass"
    };
    for (int i = 0; i < 4; ++i)
    {
        bypassButtons[static_cast<size_t> (i)] = std::make_unique<juce::ToggleButton> ("ACTIVE");
        auto& button = *bypassButtons[static_cast<size_t> (i)];
        button.setClickingTogglesState (true);
        button.setColour (juce::ToggleButton::textColourId, bright);
        button.setColour (juce::ToggleButton::tickColourId, violet);
        button.setColour (juce::ToggleButton::tickDisabledColourId, panelEdge);
        addAndMakeVisible (button);
        bypassAttachments[static_cast<size_t> (i)] =
            std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>
                (audioProcessor.parameters, bypassIDs[static_cast<size_t> (i)], button);
        button.onClick = [this, i]
        {
            auto& b = *bypassButtons[static_cast<size_t> (i)];
            b.setButtonText (b.getToggleState() ? "BYPASS" : "ACTIVE");
        };
        button.setButtonText (button.getToggleState() ? "BYPASS" : "ACTIVE");
    }

    pingPongButton.setClickingTogglesState (true);
    pingPongButton.setColour (juce::ToggleButton::textColourId, bright);
    pingPongButton.setColour (juce::ToggleButton::tickColourId, violet);
    pingPongButton.setColour (juce::ToggleButton::tickDisabledColourId, panelEdge);
    addAndMakeVisible (pingPongButton);
    pingPongAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>
        (audioProcessor.parameters, "tapePingPong", pingPongButton);

    // Set the editor size only after all child controls exist. JUCE calls resized()
    // immediately from setSize(), so doing this earlier dereferences uncreated controls.
    setSize (1000, 760);
}

void NOCTURNEFXAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (background);

    // Deep charcoal metal substrate with a restrained violet atmospheric glow.
    juce::ColourGradient atmosphere (juce::Colour::fromRGB (39, 24, 55).withAlpha (0.42f),
                                      getWidth() * 0.52f, 5.0f,
                                      juce::Colour::fromRGB (8, 10, 14), getWidth() * 0.52f,
                                      static_cast<float> (getHeight()), false);
    g.setGradientFill (atmosphere);
    g.fillAll();

    // Subtle radial halo behind the logo, built from layered translucent rings.
    for (int i = 12; i >= 1; --i)
    {
        const float r = 18.0f + static_cast<float> (i) * 13.0f;
        g.setColour (violet.withAlpha (0.012f + 0.002f * static_cast<float> (12 - i)));
        g.drawEllipse (205.0f - r, 57.0f - r * 0.55f, r * 2.0f, r * 1.1f, 3.0f);
    }

    // Sparse etched circuitry: drawn with JUCE primitives, no image assets.
    g.setColour (violet.withAlpha (0.035f));
    for (int y = 108; y < getHeight() - 12; y += 12)
        g.drawHorizontalLine (y, 20.0f, static_cast<float> (getWidth() - 20));
    g.setColour (violet.withAlpha (0.045f));
    for (int x = 34; x < getWidth() - 20; x += 48)
    {
        g.drawLine (static_cast<float> (x), 104.0f, static_cast<float> (x + 16), 116.0f, 0.7f);
        g.drawLine (static_cast<float> (x + 16), 116.0f, static_cast<float> (x + 16), 124.0f, 0.7f);
    }

    // Fine inset border and top hardware fascia.
    g.setColour (juce::Colour::fromRGB (43, 46, 47));
    g.drawRect (getLocalBounds().reduced (1), 1);
    juce::ColourGradient fascia (juce::Colour::fromRGB (38, 34, 46), 18.0f, 16.0f,
                                   juce::Colour::fromRGB (20, 22, 26), 18.0f, 98.0f, false);
    g.setGradientFill (fascia);
    g.fillRoundedRectangle (18.0f, 16.0f, 964.0f, 82.0f, 7.0f);
    g.setColour (juce::Colour::fromRGB (7, 7, 11).withAlpha (0.85f));
    g.drawRoundedRectangle (18.0f, 16.0f, 964.0f, 82.0f, 7.0f, 2.0f);
    g.setColour (juce::Colour::fromRGB (121, 105, 145).withAlpha (0.24f));
    g.drawLine (28.0f, 19.0f, 972.0f, 19.0f, 1.0f);
    g.setColour (violet.withAlpha (0.18f));
    g.drawHorizontalLine (97, 26.0f, 974.0f);

    // Purple crescent moon emblem with layered glow; replaces the old waveform/audio symbol.
    const float moonX = 70.0f, moonY = 57.0f;
    for (int layer = 5; layer >= 1; --layer)
    {
        g.setColour (violet.withAlpha (0.035f * static_cast<float> (6 - layer)));
        g.drawEllipse (moonX - 26.0f - layer * 2.0f, moonY - 26.0f - layer * 2.0f,
                       52.0f + layer * 4.0f, 52.0f + layer * 4.0f,
                       2.0f + layer * 0.35f);
    }

    // Crescent silhouette, cut inward with a second curve to create a clean lunar sliver.
    juce::Path crescent;
    crescent.startNewSubPath (moonX + 13.0f, moonY - 25.0f);
    crescent.cubicTo (moonX - 20.0f, moonY - 22.0f, moonX - 24.0f, moonY + 20.0f,
                      moonX + 11.0f, moonY + 25.0f);
    crescent.cubicTo (moonX - 2.0f, moonY + 12.0f, moonX - 3.0f, moonY - 10.0f,
                      moonX + 13.0f, moonY - 25.0f);
    crescent.closeSubPath();
    g.setColour (violet.withAlpha (0.22f));
    g.fillPath (crescent);
    g.setColour (juce::Colour::fromRGB (219, 190, 255));
    g.strokePath (crescent, juce::PathStrokeType (1.7f, juce::PathStrokeType::curved,
                                                  juce::PathStrokeType::rounded));
    juce::Path innerGlow;
    innerGlow.startNewSubPath (moonX + 8.0f, moonY - 20.0f);
    innerGlow.cubicTo (moonX - 12.0f, moonY - 13.0f, moonX - 13.0f, moonY + 14.0f,
                       moonX + 7.0f, moonY + 20.0f);
    g.setColour (violet.withAlpha (0.95f));
    g.strokePath (innerGlow, juce::PathStrokeType (2.0f, juce::PathStrokeType::curved,
                                                   juce::PathStrokeType::rounded));

    // Small thorn accents frame the moon without resembling an audio waveform.
    for (int side : { -1, 1 })
    {
        juce::Path thorn;
        thorn.startNewSubPath (moonX + side * 16.0f, moonY - 10.0f);
        thorn.lineTo (moonX + side * 29.0f, moonY - 20.0f);
        thorn.lineTo (moonX + side * 23.0f, moonY - 7.0f);
        thorn.startNewSubPath (moonX + side * 18.0f, moonY + 11.0f);
        thorn.lineTo (moonX + side * 28.0f, moonY + 19.0f);
        thorn.lineTo (moonX + side * 22.0f, moonY + 7.0f);
        g.setColour (violet.withAlpha (0.9f));
        g.strokePath (thorn, juce::PathStrokeType (1.4f));
    }

    // Gothic wordmark with a subtle dark extrusion and violet thorn crown.
    // Multi-pass embossed lettering: dark extrusion, violet underglow, then silver face.
    g.setFont (juce::Font (juce::FontOptions ("Didot", 42.0f, juce::Font::bold)));
    g.setColour (violet.withAlpha (0.16f));
    g.drawText ("NOCTURNE", 110, 21, 435, 53, juce::Justification::left);
    g.setColour (juce::Colour::fromRGB (5, 4, 9));
    g.drawText ("NOCTURNE", 113, 23, 435, 53, juce::Justification::left);
    g.setColour (juce::Colour::fromRGB (239, 228, 255));
    g.drawText ("NOCTURNE", 109, 18, 435, 53, juce::Justification::left);
    g.setColour (juce::Colour::fromRGB (255, 255, 255).withAlpha (0.24f));
    g.drawText ("NOCTURNE", 109, 17, 435, 53, juce::Justification::left);
    juce::Path crown;
    crown.startNewSubPath (112.0f, 23.0f);
    crown.lineTo (102.0f, 12.0f);
    crown.lineTo (120.0f, 19.0f);
    crown.lineTo (132.0f, 10.0f);
    crown.lineTo (140.0f, 20.0f);
    crown.lineTo (153.0f, 13.0f);
    crown.lineTo (148.0f, 24.0f);
    g.setColour (violet);
    g.strokePath (crown, juce::PathStrokeType (1.5f));
    juce::Path underline;
    underline.startNewSubPath (112.0f, 73.0f);
    underline.lineTo (365.0f, 73.0f);
    underline.lineTo (379.0f, 67.0f);
    underline.lineTo (371.0f, 77.0f);
    g.setColour (violet.withAlpha (0.9f));
    g.strokePath (underline, juce::PathStrokeType (1.5f));
    g.setColour (bright);
    g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    g.drawText ("FX", 390, 52, 36, 22, juce::Justification::left);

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
        // Recessed, layered metal module chassis.
        g.setColour (juce::Colours::black.withAlpha (0.62f));
        g.fillRoundedRectangle (card.translated (0.0f, 4.0f), 8.0f);
        juce::ColourGradient moduleMetal (juce::Colour::fromRGB (48, 43, 57),
                                          card.getX(), card.getY(),
                                          juce::Colour::fromRGB (19, 21, 26),
                                          card.getRight(), card.getBottom(), false);
        g.setGradientFill (moduleMetal);
        g.fillRoundedRectangle (card, 8.0f);
        g.setColour (juce::Colour::fromRGB (7, 8, 12).withAlpha (0.9f));
        g.drawRoundedRectangle (card, 8.0f, 2.0f);
        g.setColour (juce::Colour::fromRGB (137, 119, 157).withAlpha (0.24f));
        g.drawRoundedRectangle (card.reduced (2.0f), 6.0f, 1.0f);
        g.setColour (violet.withAlpha (0.14f));
        g.fillRoundedRectangle (card.getX() + 10.0f, card.getY() + 12.0f, 8.0f, 29.0f, 4.0f);
        g.setColour (violet);
        g.fillRoundedRectangle (card.getX() + 13.0f, card.getY() + 17.0f, 3.0f, 19.0f, 1.5f);
        g.setColour (bright);
        g.setFont (juce::Font (juce::FontOptions (13.0f, juce::Font::bold)));
        g.drawText (titles[static_cast<size_t> (i)],
                    x + 25, top + 14, cardWidth - 102, 25, juce::Justification::left);
        g.setColour (violetDim.withAlpha (0.75f));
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

    // Modular Voice panel.
    g.setColour (panel);
    g.fillRoundedRectangle (24.0f, 480.0f, static_cast<float> (getWidth() - 48), 170.0f, 7.0f);
    g.setColour (panelEdge);
    g.drawRoundedRectangle (24.0f, 480.0f, static_cast<float> (getWidth() - 48), 170.0f, 7.0f, 1.0f);
    g.setColour (violet);
    g.fillRoundedRectangle (38.0f, 495.0f, 3.0f, 26.0f, 1.5f);
    g.setColour (bright);
    g.setFont (juce::Font (juce::FontOptions (13.0f, juce::Font::bold)));
    g.drawText ("05  /  MODULAR VOICE", 51, 493, 250, 24, juce::Justification::left);
    g.setColour (muted);
    g.setFont (juce::Font (juce::FontOptions (9.0f)));
    g.drawText ("DYNAMICS-DRIVEN OSCILLATOR  /  SUB HARMONIC TEXTURE",
                51, 518, 420, 16, juce::Justification::left);

    // Master output strip.
    g.setColour (juce::Colour::fromRGB (24, 27, 28));
    g.fillRoundedRectangle (24.0f, 665.0f, static_cast<float> (getWidth() - 48), 78.0f, 7.0f);
    g.setColour (panelEdge);
    g.drawRoundedRectangle (24.0f, 665.0f, static_cast<float> (getWidth() - 48), 78.0f, 7.0f, 1.0f);
    g.setColour (violet);
    g.fillRoundedRectangle (39.0f, 679.0f, 3.0f, 48.0f, 1.5f);
    g.setColour (bright);
    g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    g.drawText ("MASTER OUTPUT", 53, 679, 170, 20, juce::Justification::left);
    g.setColour (muted);
    g.setFont (juce::Font (juce::FontOptions (9.0f)));
    g.drawText ("FINAL LEVEL", 53, 702, 150, 18, juce::Justification::left);
    g.setColour (violet.withAlpha (0.18f));
    g.fillEllipse (getWidth() - 49.0f, 694.0f, 15.0f, 15.0f);
    g.setColour (violet);
    g.fillEllipse (getWidth() - 45.0f, 698.0f, 7.0f, 7.0f);
}

void NOCTURNEFXAudioProcessorEditor::resized()
{
    const int margin = 24;
    const int gap = 14;
    const int cardWidth = (getWidth() - margin * 2 - gap * 3) / 4;
    const int top = 119;
    const std::array<int, 4> counts { 2, 3, 6, 3 };
    const std::array<int, 4> starts { 0, 2, 5, 11 };

    for (int module = 0; module < 4; ++module)
    {
        const int x = margin + module * (cardWidth + gap);
        const int count = counts[static_cast<size_t> (module)];
        const int displayColumns = module == 2 ? 3 : count;
        const int cellWidth = (cardWidth - 24) / displayColumns;
        for (int j = 0; j < count; ++j)
        {
            const int index = starts[static_cast<size_t> (module)] + j;
            const int column = module == 2 ? j % 3 : j;
            const int row = module == 2 ? j / 3 : 0;
            const int centre = x + 12 + column * cellWidth + cellWidth / 2;
            const int labelY = module == 2 ? top + 67 + row * 145 : top + 105;
            const int sliderY = module == 2 ? top + 82 + row * 145 : top + 128;
            labels[static_cast<size_t> (index)]->setBounds (centre - 39, labelY, 78, 18);
            sliders[static_cast<size_t> (index)]->setBounds (centre - 39, sliderY, 78, 112);
        }
    }

    for (int module = 0; module < 4; ++module)
    {
        const int x = margin + module * (cardWidth + gap);
        bypassButtons[static_cast<size_t> (module)]->setBounds
            (x + cardWidth - 70, top + 13, 58, 25);
    }

    pingPongButton.setBounds (margin + 2 * (cardWidth + gap) + 12, top + 310, cardWidth - 24, 22);
    const int voiceLeft = 300;
    const int voiceWidth = (getWidth() - voiceLeft - 48) / 5;
    for (int i = 0; i < 5; ++i)
    {
        const int index = 15 + i;
        const int centre = voiceLeft + i * voiceWidth + voiceWidth / 2;
        labels[static_cast<size_t> (index)]->setBounds (centre - 43, 522, 86, 16);
        sliders[static_cast<size_t> (index)]->setBounds (centre - 43, 536, 86, 106);
    }

    labels[14]->setBounds (getWidth() - 185, 674, 82, 18);
    sliders[14]->setBounds (getWidth() - 185, 688, 82, 52);
    presetSelector.setBounds (590, 40, 230, 30);
    savePresetButton.setBounds (835, 40, 125, 30);
}

NOCTURNEFXAudioProcessorEditor::~NOCTURNEFXAudioProcessorEditor()
{
    setLookAndFeel (nullptr);
}

void NOCTURNEFXAudioProcessorEditor::refreshPresetList()
{
    changingPresetList = true;
    presetSelector.clear();
    const std::array<juce::String, 8> names { "Cold Concrete", "Midnight Chorus",
        "Distant Signal", "Rusty Tape", "Blackout Hall", "Post-Punk Clean",
        "Drowned Guitar", "Nocturnal Drive" };
    presetSelector.addSectionHeading ("FACTORY PRESETS");
    for (int i = 0; i < 8; ++i) presetSelector.addItem (names[static_cast<size_t> (i)], i + 1);
    presetSelector.addSeparator();
    presetSelector.addSectionHeading ("USER PRESETS");
    juce::Array<juce::File> files;
    presetFolder.findChildFiles (files, juce::File::findFiles, false, "*.xml");
    files.sort();
    for (int i = 0; i < files.size(); ++i)
        presetSelector.addItem (files.getReference (i).getFileNameWithoutExtension(), 1000 + i);
    presetSelector.setSelectedId (1, juce::dontSendNotification);
    changingPresetList = false;
}

void NOCTURNEFXAudioProcessorEditor::loadFactoryPreset (int index)
{
    using V = std::array<float, 15>;
    static const std::array<V, 8> bank {{
        V {{ .08f,.48f,.62f,.72f,.42f,520,.46f,.28f,.12f,.10f,.04f,.86f,.58f,.42f,0 }},
        V {{ .12f,.66f,.22f,.88f,.52f,340,.38f,.24f,.08f,.20f,.08f,.78f,.42f,.30f,0 }},
        V {{ .05f,.42f,.14f,.48f,.18f,780,.62f,.42f,.18f,.34f,.14f,.92f,.72f,.48f,0 }},
        V {{ .24f,.58f,.30f,.42f,.18f,460,.58f,.34f,.62f,.38f,.12f,.72f,.55f,.32f,0 }},
        V {{ .06f,.52f,.18f,.35f,.12f,640,.32f,.24f,.06f,.08f,.02f,.98f,.68f,.62f,0 }},
        V {{ .10f,.72f,.28f,.58f,.24f,290,.22f,.12f,.04f,.06f,.02f,.60f,.40f,.18f,0 }},
        V {{ .18f,.38f,.42f,.76f,.48f,880,.72f,.52f,.32f,.26f,.12f,.99f,.78f,.70f,0 }},
        V {{ .68f,.44f,.16f,.28f,.10f,220,.18f,.10f,.10f,.08f,.02f,.68f,.42f,.22f,0 }}
    }};
    const std::array<const char*, 15> ids { "drive","tone","chorusRate","chorusDepth",
        "chorusMix","delayTime","delayFeedback","delayMix","tapeSaturation","tapeWow",
        "tapeFlutter","reverbSize","reverbDamping","reverbMix","output" };
    if (! juce::isPositiveAndBelow (index, 8)) return;
    for (size_t i = 0; i < ids.size(); ++i)
        if (auto* p = audioProcessor.parameters.getParameter (ids[i]))
            p->setValueNotifyingHost (p->convertTo0to1 (bank[static_cast<size_t> (index)][i]));
    for (const auto* id : { "tapePingPong", "preampBypass", "chorusBypass",
                             "delayBypass", "spaceBypass", "synthMix" })
        if (auto* p = audioProcessor.parameters.getParameter (id))
            p->setValueNotifyingHost (0.0f);
}

void NOCTURNEFXAudioProcessorEditor::saveUserPreset()
{
    juce::FileChooser chooser ("Save NOCTURNE FX preset", presetFolder, "*.xml");
    chooser.launchAsync (juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles,
        [this] (const juce::FileChooser& result)
        {
            const auto file = result.getResult();
            if (file == juce::File()) return;
            auto state = audioProcessor.parameters.copyState();
            std::unique_ptr<juce::XmlElement> xml (state.createXml());
            if (xml != nullptr)
            {
                const auto destination = file.hasFileExtension ("xml") ? file : file.withFileExtension ("xml");
                destination.replaceWithText (xml->toString());
                refreshPresetList();
            }
        });
}
