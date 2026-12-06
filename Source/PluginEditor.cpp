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


void NocturneLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                                 const juce::Colour&, bool highlighted, bool down)
{
    auto r = button.getLocalBounds().toFloat().reduced (1.0f);
    const bool active = button.getToggleState();
    const auto top = active ? juce::Colour::fromRGB (104, 66, 145) : juce::Colour::fromRGB (62, 60, 73);
    const auto bottom = active ? juce::Colour::fromRGB (35, 22, 54) : juce::Colour::fromRGB (18, 20, 27);
    juce::ColourGradient metal (down ? bottom : top, r.getX(), r.getY(),
                                down ? top : bottom, r.getRight(), r.getBottom(), false);
    g.setGradientFill (metal);
    g.fillRoundedRectangle (r, 5.0f);
    g.setColour (juce::Colours::black.withAlpha (0.9f));
    g.drawRoundedRectangle (r, 5.0f, 1.5f);
    g.setColour ((active ? violet : juce::Colour::fromRGB (137, 130, 151)).withAlpha (highlighted ? 0.95f : 0.55f));
    g.drawLine (r.getX() + 5.0f, r.getY() + 2.0f, r.getRight() - 5.0f, r.getY() + 2.0f, 1.0f);
    if (active)
    {
        g.setColour (violet.withAlpha (0.12f));
        g.fillRoundedRectangle (r.expanded (3.0f), 7.0f);
        g.setColour (juce::Colour::fromRGB (239, 218, 255));
        g.fillEllipse (r.getRight() - 10.0f, r.getCentreY() - 2.0f, 4.0f, 4.0f);
    }
}
void NocturneLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                                             bool highlighted, bool down)
{
    drawButtonBackground (g, button, button.findColour (juce::ToggleButton::buttonColourId),
                          highlighted, down);
    g.setColour (button.getToggleState() ? juce::Colour::fromRGB (245, 224, 255)
                                         : juce::Colour::fromRGB (164, 162, 174));
    g.setFont (juce::Font (juce::FontOptions ("Copperplate", 9.5f, juce::Font::bold)));
    g.drawText (button.getButtonText(), button.getLocalBounds().reduced (5, 1),
                juce::Justification::centred);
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
    setSize (1200, 850);
}

void NOCTURNEFXAudioProcessorEditor::paint (juce::Graphics& g)
{
    const float w = static_cast<float> (getWidth());
    const float h = static_cast<float> (getHeight());
    g.fillAll (juce::Colour::fromRGB (8, 9, 13));

    // Layered blackened-steel substrate with a restrained amethyst light source.
    juce::ColourGradient base (juce::Colour::fromRGB (42, 29, 55), 170.0f, 0.0f,
                               juce::Colour::fromRGB (8, 10, 15), w, h, false);
    g.setGradientFill (base);
    g.fillAll();
    for (int i = 0; i < 9; ++i)
    {
        const float inset = 10.0f + i * 2.0f;
        g.setColour (juce::Colour::fromRGB (117, 91, 145).withAlpha (0.025f));
        g.drawRoundedRectangle (inset, inset, w - inset * 2.0f, h - inset * 2.0f,
                                12.0f, 1.0f);
    }

    // Brushed-metal microtexture and fine engraved guide lines.
    g.setColour (juce::Colours::white.withAlpha (0.018f));
    for (int y = 8; y < getHeight(); y += 5)
        g.drawHorizontalLine (y, 8.0f, w - 8.0f);
    g.setColour (juce::Colour::fromRGB (145, 113, 174).withAlpha (0.045f));
    for (int x = 22; x < getWidth(); x += 64)
    {
        g.drawLine ((float) x, 112.0f, (float) x + 18.0f, 122.0f, 0.8f);
        g.drawLine ((float) x + 18.0f, 122.0f, (float) x + 18.0f, h - 18.0f, 0.5f);
    }

    auto drawScrew = [&g] (float x, float y)
    {
        juce::ColourGradient metal (juce::Colour::fromRGB (137, 133, 147), x - 3.0f, y - 3.0f,
                                    juce::Colour::fromRGB (23, 24, 31), x + 3.0f, y + 3.0f, false);
        g.setGradientFill (metal);
        g.fillEllipse (x - 4.0f, y - 4.0f, 8.0f, 8.0f);
        g.setColour (juce::Colours::black.withAlpha (0.8f));
        g.drawLine (x - 2.0f, y - 1.8f, x + 2.0f, y + 1.8f, 1.0f);
    };

    // Header is a separate machined fascia with inset rails and hardware.
    juce::Rectangle<float> header (18.0f, 16.0f, w - 36.0f, 98.0f);
    g.setColour (juce::Colours::black.withAlpha (0.8f));
    g.fillRoundedRectangle (header.translated (0.0f, 4.0f), 9.0f);
    juce::ColourGradient headMetal (juce::Colour::fromRGB (55, 47, 65),
                                    header.getX(), header.getY(),
                                    juce::Colour::fromRGB (18, 20, 27),
                                    header.getRight(), header.getBottom(), false);
    g.setGradientFill (headMetal);
    g.fillRoundedRectangle (header, 9.0f);
    g.setColour (juce::Colour::fromRGB (5, 6, 10));
    g.drawRoundedRectangle (header, 9.0f, 2.0f);
    g.setColour (juce::Colour::fromRGB (178, 156, 202).withAlpha (0.23f));
    g.drawLine (30.0f, 19.0f, w - 30.0f, 19.0f, 1.0f);
    g.setColour (violet.withAlpha (0.42f));
    g.drawLine (30.0f, 111.0f, w - 30.0f, 111.0f, 1.0f);
    drawScrew (31.0f, 31.0f); drawScrew (w - 31.0f, 31.0f);
    drawScrew (31.0f, 98.0f); drawScrew (w - 31.0f, 98.0f);

    // Custom crescent insignia: luminous violet edge with a dark metallic body.
    const float mx = 78.0f, my = 64.0f;
    for (int i = 8; i >= 1; --i)
    {
        g.setColour (violet.withAlpha (0.018f * (float) i));
        g.drawEllipse (mx - 31.0f - i * 2.0f, my - 31.0f - i * 2.0f,
                       62.0f + i * 4.0f, 62.0f + i * 4.0f, 2.0f + i * 0.5f);
    }
    juce::Path moon;
    moon.startNewSubPath (mx + 15.0f, my - 28.0f);
    moon.cubicTo (mx - 24.0f, my - 25.0f, mx - 29.0f, my + 22.0f, mx + 12.0f, my + 28.0f);
    moon.cubicTo (mx - 5.0f, my + 13.0f, mx - 5.0f, my - 13.0f, mx + 15.0f, my - 28.0f);
    moon.closeSubPath();
    g.setColour (juce::Colour::fromRGB (91, 51, 135).withAlpha (0.55f));
    g.fillPath (moon);
    g.setColour (juce::Colour::fromRGB (231, 207, 255));
    g.strokePath (moon, juce::PathStrokeType (2.2f, juce::PathStrokeType::curved,
                                               juce::PathStrokeType::rounded));
    juce::Path thorns;
    thorns.startNewSubPath (mx - 23.0f, my - 15.0f);
    thorns.lineTo (mx - 39.0f, my - 28.0f);
    thorns.lineTo (mx - 32.0f, my - 10.0f);
    thorns.startNewSubPath (mx + 19.0f, my + 12.0f);
    thorns.lineTo (mx + 37.0f, my + 24.0f);
    thorns.lineTo (mx + 29.0f, my + 6.0f);
    thorns.startNewSubPath (mx - 5.0f, my - 29.0f);
    thorns.lineTo (mx - 12.0f, my - 42.0f);
    thorns.lineTo (mx + 3.0f, my - 32.0f);
    g.setColour (violet);
    g.strokePath (thorns, juce::PathStrokeType (1.8f, juce::PathStrokeType::curved,
                                                 juce::PathStrokeType::rounded));

    // Thorned black-metal wordmark: sharp custom branches frame the lettering.
    g.setFont (juce::Font (juce::FontOptions ("Didot", 53.0f, juce::Font::bold)));
    g.setColour (juce::Colours::black.withAlpha (0.95f));
    g.drawText ("NOCTURNE", 119, 30, 490, 62, juce::Justification::left);
    g.setColour (violet.withAlpha (0.26f));
    g.drawText ("NOCTURNE", 115, 27, 490, 62, juce::Justification::left);
    g.setColour (juce::Colour::fromRGB (236, 228, 247));
    g.drawText ("NOCTURNE", 117, 25, 490, 62, juce::Justification::left);
    g.setColour (juce::Colours::white.withAlpha (0.3f));
    g.drawText ("NOCTURNE", 117, 24, 490, 62, juce::Justification::left);
    juce::Path crown;
    crown.startNewSubPath (119, 31); crown.lineTo (107, 16); crown.lineTo (128, 27);
    crown.lineTo (145, 11); crown.lineTo (154, 27); crown.lineTo (173, 14);
    crown.lineTo (168, 31); crown.lineTo (189, 22); crown.lineTo (181, 34);
    g.setColour (violet.withAlpha (0.95f));
    g.strokePath (crown, juce::PathStrokeType (1.8f));
    juce::Path lowerThorns;
    lowerThorns.startNewSubPath (123, 86); lowerThorns.lineTo (109, 98);
    lowerThorns.lineTo (132, 92); lowerThorns.lineTo (146, 100);
    lowerThorns.lineTo (157, 91); lowerThorns.lineTo (177, 96);
    g.strokePath (lowerThorns, juce::PathStrokeType (1.2f));
    g.setFont (juce::Font (juce::FontOptions ("Copperplate", 13.0f, juce::Font::bold)));
    g.setColour (bright);
    g.drawText ("FX", 553, 66, 36, 22, juce::Justification::centredLeft);
    g.setFont (juce::Font (juce::FontOptions (9.0f)));
    g.setColour (violet.withAlpha (0.9f));
    g.drawText ("DARKNESS / SPACE / MOVEMENT", 122, 91, 300, 13, juce::Justification::left);

    // Each effect is a separate instrument-like metal module.
    const std::array<juce::String, 4> names { "01  PREAMP", "02  CHORUS",
                                               "03  TAPE ECHO", "04  SPACE" };
    const std::array<juce::String, 4> descriptors {
        "ANALOG SATURATION  /  TONE SHAPING",
        "DETUNED MODULATION  /  STEREO WIDTH",
        "MAGNETIC REPEATS  /  TAPE INSTABILITY",
        "DARK REVERB  /  SPATIAL DECAY"
    };
    const int left = 24, top1 = 132, top2 = 410, cw = 564, ch = 260, gap = 24;
    for (int i = 0; i < 4; ++i)
    {
        const int x = left + (i % 2) * (cw + gap);
        const int y = i < 2 ? top1 : top2;
        juce::Rectangle<float> r ((float) x, (float) y, (float) cw, (float) ch);
        g.setColour (juce::Colours::black.withAlpha (0.86f));
        g.fillRoundedRectangle (r.translated (0.0f, 5.0f), 9.0f);
        juce::ColourGradient steel (juce::Colour::fromRGB (57, 52, 66), x, y,
                                    juce::Colour::fromRGB (17, 20, 27), x + cw, y + ch, false);
        g.setGradientFill (steel);
        g.fillRoundedRectangle (r, 9.0f);
        g.setColour (juce::Colour::fromRGB (5, 6, 10));
        g.drawRoundedRectangle (r, 9.0f, 2.0f);
        g.setColour (juce::Colour::fromRGB (158, 143, 177).withAlpha (0.19f));
        g.drawRoundedRectangle (r.reduced (2.0f), 7.0f, 1.0f);
        // Bevelled header rail and violet edge-light.
        juce::ColourGradient rail (juce::Colour::fromRGB (71, 61, 83), x + 8.0f, y + 8.0f,
                                   juce::Colour::fromRGB (29, 28, 39), x + cw - 8.0f, y + 44.0f, false);
        g.setGradientFill (rail);
        g.fillRoundedRectangle (x + 8.0f, y + 8.0f, cw - 16.0f, 40.0f, 5.0f);
        g.setColour (violet.withAlpha (0.8f));
        g.fillRoundedRectangle (x + 13.0f, y + 15.0f, 3.0f, 25.0f, 1.5f);
        g.setColour (bright);
        g.setFont (juce::Font (juce::FontOptions ("Copperplate", 16.0f, juce::Font::bold)));
        g.drawText (names[(size_t) i], x + 27, y + 13, 260, 26, juce::Justification::left);
        g.setColour (muted);
        g.setFont (juce::Font (juce::FontOptions (8.5f)));
        g.drawText (descriptors[(size_t) i], x + 28, y + 37, 350, 12, juce::Justification::left);
        g.setColour (violet.withAlpha (0.24f));
        g.drawLine ((float) x + 15, (float) y + 54, (float) x + cw - 15, (float) y + 54, 1.0f);
        // Dark inset lower deck with subtle machining marks.
        g.setColour (juce::Colours::black.withAlpha (0.18f));
        g.fillRoundedRectangle (x + 13.0f, y + 60.0f, cw - 26.0f, ch - 72.0f, 6.0f);
        g.setColour (juce::Colour::fromRGB (150, 130, 171).withAlpha (0.08f));
        for (int k = 0; k < 8; ++k)
            g.drawVerticalLine (x + 22 + k * 4, (float) y + 65, (float) y + ch - 18);
        // Fasteners at the module corners.
        drawScrew ((float) x + 12, (float) y + 12);
        drawScrew ((float) x + cw - 12, (float) y + 12);
        drawScrew ((float) x + 12, (float) y + ch - 12);
        drawScrew ((float) x + cw - 12, (float) y + ch - 12);
    }

    // Modular Voice becomes a fifth dedicated module, with its own illuminated rail.
    juce::Rectangle<float> voice (24.0f, 688.0f, w - 48.0f, 140.0f);
    g.setColour (juce::Colours::black.withAlpha (0.85f));
    g.fillRoundedRectangle (voice.translated (0.0f, 4.0f), 8.0f);
    juce::ColourGradient voiceMetal (juce::Colour::fromRGB (48, 43, 58), 24.0f, 688.0f,
                                     juce::Colour::fromRGB (17, 20, 27), w - 24.0f, 828.0f, false);
    g.setGradientFill (voiceMetal);
    g.fillRoundedRectangle (voice, 8.0f);
    g.setColour (juce::Colour::fromRGB (5, 6, 10));
    g.drawRoundedRectangle (voice, 8.0f, 1.8f);
    g.setColour (violet.withAlpha (0.8f));
    g.fillRoundedRectangle (39.0f, 701.0f, 3.0f, 25.0f, 1.5f);
    g.setColour (bright);
    g.setFont (juce::Font (juce::FontOptions ("Copperplate", 14.0f, juce::Font::bold)));
    g.drawText ("05  MODULAR VOICE", 53, 699, 245, 23, juce::Justification::left);
    g.setColour (muted);
    g.setFont (juce::Font (juce::FontOptions (8.5f)));
    g.drawText ("DYNAMICS-DRIVEN OSCILLATOR  /  SUB HARMONIC TEXTURE",
                53, 720, 390, 13, juce::Justification::left);
    g.setColour (violet.withAlpha (0.2f));
    g.drawLine (40.0f, 737.0f, w - 40.0f, 737.0f, 1.0f);
    g.setColour (muted.withAlpha (0.6f));
    g.setFont (juce::Font (juce::FontOptions (8.0f)));
    g.drawText ("OUTPUT STAGE", 1000, 91, 150, 12, juce::Justification::right);

    // A small footer line gives the instrument a finished hardware-panel edge.
    g.setColour (violet.withAlpha (0.28f));
    g.drawLine (25.0f, h - 8.0f, w - 25.0f, h - 8.0f, 1.0f);
}

void NOCTURNEFXAudioProcessorEditor::resized()
{
    const int left = 24, top1 = 132, top2 = 410, cw = 564, ch = 260, gap = 24;
    const std::array<int, 4> counts { 2, 3, 6, 3 };
    const std::array<int, 4> starts { 0, 2, 5, 11 };

    for (int module = 0; module < 4; ++module)
    {
        const int x = left + (module % 2) * (cw + gap);
        const int y = module < 2 ? top1 : top2;
        const int count = counts[(size_t) module];
        const int columns = module == 2 ? 3 : count;
        const int cell = (cw - 38) / columns;
        for (int j = 0; j < count; ++j)
        {
            const int index = starts[(size_t) module] + j;
            const int col = module == 2 ? j % 3 : j;
            const int row = module == 2 ? j / 3 : 0;
            const int centre = x + 19 + col * cell + cell / 2;
            const int labelY = y + (module == 2 ? 61 + row * 91 : 76);
            const int sliderY = y + (module == 2 ? 73 + row * 91 : 92);
            const int sliderH = module == 2 ? 82 : 130;
            labels[(size_t) index]->setBounds (centre - 43, labelY, 86, 17);
            sliders[(size_t) index]->setBounds (centre - 45, sliderY, 90, sliderH);
        }
    }

    // Physical-style illuminated active/bypass switches sit in each module header.
    for (int module = 0; module < 4; ++module)
    {
        const int x = left + (module % 2) * (cw + gap);
        const int y = module < 2 ? top1 : top2;
        bypassButtons[(size_t) module]->setBounds (x + cw - 102, y + 15, 88, 27);
    }
    pingPongButton.setBounds (left + (cw + gap) + cw - 211, top1 + 15, 98, 27);

    // Five independent voice controls in a single recessed lower deck.
    const int voiceLeft = 310;
    const int voiceWidth = (getWidth() - voiceLeft - 56) / 5;
    for (int i = 0; i < 5; ++i)
    {
        const int index = 15 + i;
        const int centre = voiceLeft + i * voiceWidth + voiceWidth / 2;
        labels[(size_t) index]->setBounds (centre - 43, 700, 86, 16);
        sliders[(size_t) index]->setBounds (centre - 44, 712, 88, 112);
    }

    // Master output remains available in the header; no audio controls are removed.
    labels[14]->setBounds (getWidth() - 174, 43, 74, 16);
    sliders[14]->setBounds (getWidth() - 180, 54, 170, 52);
    presetSelector.setBounds (650, 48, 210, 30);
    savePresetButton.setBounds (874, 48, 116, 30);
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
