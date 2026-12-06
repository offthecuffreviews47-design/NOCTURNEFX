#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "BinaryData.h"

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
    const auto lamp = active ? juce::Colour::fromRGB (207, 151, 255)
                             : juce::Colour::fromRGB (76, 77, 94);
    if (active)
    {
        g.setColour (violet.withAlpha (0.18f));
        g.fillRoundedRectangle (r.expanded (5.0f), 8.0f);
    }
    g.setColour (juce::Colour::fromRGB (2, 3, 8));
    g.fillRoundedRectangle (r.expanded (1.0f), 6.0f);
    juce::ColourGradient shell (down ? juce::Colour::fromRGB (15, 12, 24)
                                     : juce::Colour::fromRGB (112, 105, 128),
                                r.getX(), r.getY(), juce::Colour::fromRGB (12, 13, 21),
                                r.getRight(), r.getBottom(), false);
    g.setGradientFill (shell);
    g.fillRoundedRectangle (r, 5.0f);
    g.setColour (juce::Colour::fromRGB (3, 4, 9));
    g.drawRoundedRectangle (r, 5.0f, 1.4f);
    auto inset = r.reduced (3.0f);
    juce::ColourGradient face (active ? juce::Colour::fromRGB (72, 42, 101)
                                      : juce::Colour::fromRGB (43, 44, 58),
                               inset.getX(), inset.getY(),
                               active ? juce::Colour::fromRGB (17, 12, 28)
                                      : juce::Colour::fromRGB (13, 15, 23),
                               inset.getRight(), inset.getBottom(), false);
    g.setGradientFill (face);
    g.fillRoundedRectangle (inset, 3.5f);
    g.setColour (juce::Colour::fromRGB (205, 190, 222).withAlpha (0.23f));
    g.drawLine (inset.getX() + 4.0f, inset.getY() + 1.0f,
                inset.getRight() - 4.0f, inset.getY() + 1.0f, 0.8f);
    g.setColour (lamp.withAlpha (active ? 0.22f : 0.10f));
    g.fillEllipse (r.getRight() - 14.0f, r.getCentreY() - 5.0f, 10.0f, 10.0f);
    g.setColour (lamp);
    g.fillEllipse (r.getRight() - 11.0f, r.getCentreY() - 2.0f, 4.0f, 4.0f);
    g.setColour (active ? juce::Colour::fromRGB (247, 228, 255)
                        : juce::Colour::fromRGB (159, 153, 174));
    g.drawLine (r.getX() + 6.0f, r.getBottom() - 2.0f,
                r.getRight() - 6.0f, r.getBottom() - 2.0f, 0.7f);
}
void NocturneLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                                             bool highlighted, bool down)
{
    drawButtonBackground (g, button, juce::Colours::transparentBlack,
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

    // Outer knurled metal ring: individually machined teeth catch the violet edge light.
    for (int tooth = 0; tooth < 48; ++tooth)
    {
        const float a = juce::MathConstants<float>::twoPi * static_cast<float> (tooth) / 48.0f;
        const float r0 = radius - 1.0f;
        const float r1 = radius + (tooth % 4 == 0 ? 5.0f : 2.5f);
        g.setColour (tooth % 4 == 0 ? juce::Colour::fromRGB (193, 177, 214).withAlpha (0.78f)
                                    : juce::Colour::fromRGB (83, 78, 100).withAlpha (0.9f));
        g.drawLine (cx + std::cos (a) * r0, cy + std::sin (a) * r0,
                    cx + std::cos (a) * r1, cy + std::sin (a) * r1,
                    tooth % 4 == 0 ? 1.7f : 1.0f);
    }
    g.setColour (juce::Colour::fromRGB (9, 9, 15));
    g.drawEllipse (cx - radius + 2.0f, cy - radius + 2.0f,
                   diameter - 4.0f, diameter - 4.0f, 2.2f);
    g.setColour (juce::Colour::fromRGB (178, 161, 201).withAlpha (0.22f));
    g.drawEllipse (cx - radius + 4.0f, cy - radius + 4.0f,
                   diameter - 8.0f, diameter - 8.0f, 0.8f);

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

    // Sculpted central hub, inset jewel and radial fasteners.
    g.setColour (juce::Colour::fromRGB (5, 6, 12));
    g.fillEllipse (cx - 10.0f, cy - 10.0f, 20.0f, 20.0f);
    juce::ColourGradient hub (juce::Colour::fromRGB (186, 170, 207), cx - 7.0f, cy - 8.0f,
                              juce::Colour::fromRGB (28, 23, 40), cx + 8.0f, cy + 9.0f, false);
    g.setGradientFill (hub);
    g.fillEllipse (cx - 7.5f, cy - 7.5f, 15.0f, 15.0f);
    g.setColour (violet.withAlpha (0.65f));
    g.drawEllipse (cx - 4.5f, cy - 4.5f, 9.0f, 9.0f, 0.9f);
    g.setColour (juce::Colour::fromRGB (239, 221, 255));
    g.fillEllipse (cx - 1.5f, cy - 1.5f, 3.0f, 3.0f);
    for (int bolt = 0; bolt < 6; ++bolt)
    {
        const float a = juce::MathConstants<float>::twoPi * static_cast<float> (bolt) / 6.0f;
        const float bx = cx + std::cos (a) * (faceR * 0.72f);
        const float by = cy + std::sin (a) * (faceR * 0.72f);
        g.setColour (juce::Colour::fromRGB (5, 6, 11));
        g.fillEllipse (bx - 2.0f, by - 2.0f, 4.0f, 4.0f);
        g.setColour (juce::Colour::fromRGB (176, 164, 193).withAlpha (0.8f));
        g.drawEllipse (bx - 1.6f, by - 1.6f, 3.2f, 3.2f, 0.65f);
        g.drawLine (bx - 0.8f, by, bx + 0.8f, by, 0.55f);
    }
    g.setColour (juce::Colours::white.withAlpha (0.15f));
    g.drawLine (cx - faceR * 0.52f, cy - faceR * 0.60f,
                cx + faceR * 0.06f, cy - faceR * 0.84f, 1.0f);
}
NOCTURNEFXAudioProcessorEditor::~NOCTURNEFXAudioProcessorEditor()
{
    setLookAndFeel (nullptr);
}

NOCTURNEFXAudioProcessorEditor::NOCTURNEFXAudioProcessorEditor (NOCTURNEFXAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&nocturneLookAndFeel);
    if (auto svg = juce::XmlDocument::parse (juce::String::fromUTF8 (BinaryData::NocturneBackground_svg,
                                                                      BinaryData::NocturneBackground_svgSize)))
        backgroundArtwork = juce::Drawable::createFromSVG (*svg);
    if (auto svg = juce::XmlDocument::parse (juce::String::fromUTF8 (BinaryData::NocturneSigil_svg,
                                                                      BinaryData::NocturneSigil_svgSize)))
        sigilArtwork = juce::Drawable::createFromSVG (*svg);
    if (auto svg = juce::XmlDocument::parse (juce::String::fromUTF8 (BinaryData::NocturneWordmark_svg,
                                                                      BinaryData::NocturneWordmark_svgSize)))
        wordmarkArtwork = juce::Drawable::createFromSVG (*svg);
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
    setSize (1280, 900);
}

void NOCTURNEFXAudioProcessorEditor::paint (juce::Graphics& g)
{
    const float w = static_cast<float> (getWidth());
    const float h = static_cast<float> (getHeight());
    g.fillAll (juce::Colour::fromRGB (5, 6, 11));

    juce::ColourGradient atmosphere (juce::Colour::fromRGB (49, 28, 69), 120.0f, 20.0f,
                                     juce::Colour::fromRGB (5, 7, 13), w, h, false);
    g.setGradientFill (atmosphere);
    g.fillAll();
    if (backgroundArtwork != nullptr)
        backgroundArtwork->drawWithin (g, juce::Rectangle<float> (0, 0, w, h),
                                       juce::RectanglePlacement::stretchToFit, 0.92f);

    const auto steelDark = juce::Colour::fromRGB (10, 13, 21);
    const auto steelMid = juce::Colour::fromRGB (31, 34, 47);
    const auto silver = juce::Colour::fromRGB (168, 160, 181);
    const auto lavender = juce::Colour::fromRGB (204, 161, 255);

    auto drawScrew = [&g] (float x, float y)
    {
        juce::ColourGradient metal (juce::Colour::fromRGB (178, 170, 192), x - 3.0f, y - 3.0f,
                                    juce::Colour::fromRGB (20, 21, 30), x + 4.0f, y + 4.0f, false);
        g.setGradientFill (metal);
        g.fillEllipse (x - 4.0f, y - 4.0f, 8.0f, 8.0f);
        g.setColour (juce::Colours::black.withAlpha (0.9f));
        g.drawLine (x - 2.0f, y + 1.5f, x + 2.0f, y - 1.5f, 1.0f);
        g.setColour (juce::Colours::white.withAlpha (0.22f));
        g.drawEllipse (x - 3.2f, y - 3.2f, 6.4f, 6.4f, 0.6f);
    };

    // Top control fascia: a single continuous piece of dark machined alloy.
    juce::Rectangle<float> header (18.0f, 16.0f, w - 36.0f, 112.0f);
    g.setColour (juce::Colours::black.withAlpha (0.9f));
    g.fillRoundedRectangle (header.translated (0.0f, 6.0f), 10.0f);
    juce::ColourGradient headerMetal (juce::Colour::fromRGB (65, 54, 78), 20.0f, 16.0f,
                                      juce::Colour::fromRGB (13, 17, 27), w - 20.0f, 128.0f, false);
    g.setGradientFill (headerMetal);
    g.fillRoundedRectangle (header, 10.0f);
    g.setColour (juce::Colour::fromRGB (4, 5, 9));
    g.drawRoundedRectangle (header, 10.0f, 2.0f);
    g.setColour (silver.withAlpha (0.25f));
    g.drawRoundedRectangle (header.reduced (3.0f), 8.0f, 0.8f);
    g.setColour (lavender.withAlpha (0.58f));
    g.fillRoundedRectangle (30.0f, 121.0f, w - 60.0f, 1.2f, 0.6f);
    g.setColour (juce::Colours::white.withAlpha (0.045f));
    g.drawLine (34.0f, 20.0f, w - 34.0f, 20.0f, 1.0f);
    drawScrew (31.0f, 31.0f); drawScrew (w - 31.0f, 31.0f);
    drawScrew (31.0f, 113.0f); drawScrew (w - 31.0f, 113.0f);

    // Full custom vector wordmark: thorn-wrapped crescent and dimensional NOCTURNE FX lettering.
    if (wordmarkArtwork != nullptr)
        wordmarkArtwork->drawWithin (g, juce::Rectangle<float> (30.0f, 19.0f, 638.0f, 98.0f),
                                     juce::RectanglePlacement::centred, 1.0f);

    // Preset controls are integrated into the fascia rather than floating over the panel.
    g.setColour (muted);
    g.setFont (juce::Font (juce::FontOptions (8.0f, juce::Font::bold)));
    g.drawText ("PATCH LIBRARY", 690, 34, 190, 12, juce::Justification::left);
    g.drawText ("MASTER", 1088, 34, 150, 12, juce::Justification::left);
    g.setColour (violet.withAlpha (0.25f));
    g.drawLine (675.0f, 30.0f, 675.0f, 111.0f, 1.0f);
    g.drawLine (1048.0f, 30.0f, 1048.0f, 111.0f, 1.0f);

    // Four tall, individually machined effect bays create a signal-console layout.
    const std::array<juce::String, 4> names { "PREAMP", "CHORUS", "TAPE ECHO", "SPACE" };
    const std::array<juce::String, 4> descriptors {
        "INPUT / SATURATION", "MODULATION / WIDTH",
        "MAGNETIC LOOP / INSTABILITY", "AMBIENCE / DECAY"
    };
    const std::array<juce::String, 4> indices { "01", "02", "03", "04" };
    const std::array<juce::Colour, 4> accents {
        juce::Colour::fromRGB (194, 129, 255),
        juce::Colour::fromRGB (143, 133, 255),
        juce::Colour::fromRGB (211, 116, 220),
        juce::Colour::fromRGB (154, 157, 255)
    };

    for (int i = 0; i < 4; ++i)
    {
        const float x = 22.0f + static_cast<float> (i) * 310.0f;
        const float y = 150.0f;
        const float pw = 296.0f;
        const float ph = 520.0f;
        const auto accent = accents[(size_t) i];
        juce::Rectangle<float> bay (x, y, pw, ph);

        g.setColour (juce::Colours::black.withAlpha (0.92f));
        g.fillRoundedRectangle (bay.translated (0.0f, 6.0f), 8.0f);
        juce::ColourGradient body (juce::Colour::fromRGB (49, 46, 62), x, y,
                                   juce::Colour::fromRGB (12, 16, 26), x + pw, y + ph, false);
        g.setGradientFill (body);
        g.fillRoundedRectangle (bay, 8.0f);
        g.setColour (juce::Colour::fromRGB (3, 5, 10));
        g.drawRoundedRectangle (bay, 8.0f, 2.0f);
        g.setColour (silver.withAlpha (0.18f));
        g.drawRoundedRectangle (bay.reduced (2.0f), 6.0f, 0.8f);

        // Recessed top rail and side rails; light is deliberately asymmetric.
        juce::ColourGradient rail (juce::Colour::fromRGB (74, 63, 91), x + 8.0f, y + 8.0f,
                                   juce::Colour::fromRGB (21, 24, 36), x + pw - 8.0f, y + 59.0f, false);
        g.setGradientFill (rail);
        g.fillRoundedRectangle (x + 8.0f, y + 8.0f, pw - 16.0f, 56.0f, 5.0f);
        g.setColour (accent.withAlpha (0.95f));
        g.fillRoundedRectangle (x + 12.0f, y + 16.0f, 2.5f, 37.0f, 1.0f);
        g.setColour (accent.withAlpha (0.22f));
        g.fillRoundedRectangle (x + 15.0f, y + 68.0f, 1.0f, ph - 88.0f, 0.5f);
        g.fillRoundedRectangle (x + pw - 16.0f, y + 68.0f, 1.0f, ph - 88.0f, 0.5f);

        g.setColour (accent.withAlpha (0.17f));
        g.setFont (juce::Font (juce::FontOptions ("Arial", 54.0f, juce::Font::bold)));
        g.drawText (indices[(size_t) i], (int) x + 18, (int) y + 76, 80, 66,
                    juce::Justification::left);
        g.setColour (bright);
        g.setFont (juce::Font (juce::FontOptions ("Copperplate", 17.0f, juce::Font::bold)));
        g.drawText (names[(size_t) i], (int) x + 24, (int) y + 20, 170, 23,
                    juce::Justification::left);
        g.setColour (muted);
        g.setFont (juce::Font (juce::FontOptions ("Arial", 8.0f, juce::Font::bold)));
        g.drawText (descriptors[(size_t) i], (int) x + 25, (int) y + 43, 220, 13,
                    juce::Justification::left);

        // Etched waveform traces and measurement marks add depth without obscuring controls.
        g.setColour (accent.withAlpha (0.075f));
        juce::Path trace;
        const float traceY = y + 105.0f;
        trace.startNewSubPath (x + 24.0f, traceY + 18.0f);
        for (int k = 0; k < 10; ++k)
        {
            const float px = x + 24.0f + static_cast<float> (k) * 27.0f;
            const float py = traceY + 18.0f + std::sin (static_cast<float> (k) * 1.7f + i) * (7.0f + (i + 1) * 2.0f);
            trace.lineTo (px, py);
        }
        g.strokePath (trace, juce::PathStrokeType (1.1f));
        g.setColour (accent.withAlpha (0.16f));
        for (int k = 0; k < 8; ++k)
        {
            const float tx = x + 25.0f + k * 34.0f;
            g.drawLine (tx, y + 136.0f, tx, y + 143.0f + (k % 3) * 3.0f, 0.8f);
        }

        // Recessed instrument deck and tiny hardware fasteners.
        g.setColour (steelDark.withAlpha (0.68f));
        g.fillRoundedRectangle (x + 12.0f, y + 151.0f, pw - 24.0f, ph - 164.0f, 5.0f);
        g.setColour (accent.withAlpha (0.13f));
        g.drawRoundedRectangle (x + 13.0f, y + 152.0f, pw - 26.0f, ph - 166.0f, 4.0f, 0.8f);
        g.setColour (juce::Colours::white.withAlpha (0.035f));
        for (int k = 0; k < 15; ++k)
            g.drawHorizontalLine ((int) (y + 160.0f + k * 31.0f), x + 18.0f, x + pw - 18.0f);
        drawScrew (x + 12.0f, y + 12.0f);
        drawScrew (x + pw - 12.0f, y + 12.0f);
        drawScrew (x + 12.0f, y + ph - 12.0f);
        drawScrew (x + pw - 12.0f, y + ph - 12.0f);
    }

    // The lower voice section is a wide modular expansion bay, not a fifth generic card.
    juce::Rectangle<float> voice (22.0f, 690.0f, w - 44.0f, 184.0f);
    g.setColour (juce::Colours::black.withAlpha (0.94f));
    g.fillRoundedRectangle (voice.translated (0.0f, 5.0f), 8.0f);
    juce::ColourGradient voiceMetal (juce::Colour::fromRGB (53, 44, 68), 22.0f, 690.0f,
                                     juce::Colour::fromRGB (10, 15, 25), w - 22.0f, 874.0f, false);
    g.setGradientFill (voiceMetal);
    g.fillRoundedRectangle (voice, 8.0f);
    g.setColour (juce::Colour::fromRGB (4, 5, 10));
    g.drawRoundedRectangle (voice, 8.0f, 1.8f);
    g.setColour (lavender.withAlpha (0.7f));
    g.fillRoundedRectangle (34.0f, 704.0f, 3.0f, 46.0f, 1.5f);
    g.setColour (bright);
    g.setFont (juce::Font (juce::FontOptions ("Copperplate", 15.0f, juce::Font::bold)));
    g.drawText ("05  MODULAR VOICE", 49, 704, 235, 22, juce::Justification::left);
    g.setColour (muted);
    g.setFont (juce::Font (juce::FontOptions ("Arial", 8.5f, juce::Font::plain)));
    g.drawText ("DYNAMICS-DRIVEN OSCILLATOR", 50, 730, 220, 13, juce::Justification::left);
    g.drawText ("SUB TEXTURE / MODULATION", 50, 745, 220, 13, juce::Justification::left);
    g.setColour (violet.withAlpha (0.22f));
    g.drawLine (300.0f, 705.0f, 300.0f, 858.0f, 1.0f);
    g.setColour (lavender.withAlpha (0.24f));
    g.drawLine (36.0f, 862.0f, w - 36.0f, 862.0f, 1.0f);

    // Minimal etched legends below the signal bays.
    g.setColour (muted.withAlpha (0.62f));
    g.setFont (juce::Font (juce::FontOptions ("Arial", 7.0f, juce::Font::bold)));
    g.drawText ("SIGNAL FLOW  /  INPUT  →  MODULATION  →  MAGNETIC DELAY  →  SPACE",
                30, 676, 650, 10, juce::Justification::left);
    g.drawText ("NOCTURNE FX  •  ANALOG-INSPIRED PROCESSING",
                30, 882, 500, 10, juce::Justification::left);
}

void NOCTURNEFXAudioProcessorEditor::resized()
{
    const int panelTop = 150;
    const int panelWidth = 296;
    const int panelGap = 14;
    const std::array<int, 4> counts { 2, 3, 6, 3 };
    const std::array<int, 4> starts { 0, 2, 5, 11 };

    for (int module = 0; module < 4; ++module)
    {
        const int x = 22 + module * (panelWidth + panelGap);
        const int count = counts[(size_t) module];
        const int columns = module == 0 ? 2 : (module == 2 ? 3 : 3);
        const int cell = (panelWidth - 28) / columns;
        for (int j = 0; j < count; ++j)
        {
            const int index = starts[(size_t) module] + j;
            const int col = module == 0 ? j : (module == 2 ? j % 3 : j);
            const int row = module == 2 ? j / 3 : 0;
            const int centre = x + 14 + col * cell + cell / 2;
            const int labelY = panelTop + (module == 2 ? 95 + row * 185 : 190);
            const int sliderY = panelTop + (module == 2 ? 109 + row * 185 : 207);
            const int sliderH = module == 2 ? 164 : (module == 0 ? 190 : 188);
            const int sliderW = module == 0 ? 118 : (module == 2 ? 84 : 86);
            labels[(size_t) index]->setBounds (centre - 45, labelY, 90, 18);
            sliders[(size_t) index]->setBounds (centre - sliderW / 2, sliderY, sliderW, sliderH);
        }
    }

    // Each module keeps its own hard bypass control in the top rail.
    for (int module = 0; module < 4; ++module)
    {
        const int x = 22 + module * (panelWidth + panelGap);
        bypassButtons[(size_t) module]->setBounds (x + panelWidth - 101, panelTop + 17, 88, 27);
    }
    pingPongButton.setBounds (22 + 2 * (panelWidth + panelGap) + panelWidth - 207,
                              panelTop + 17, 98, 27);

    // Voice controls share one horizontal expansion bay, with a dedicated title zone.
    const int voiceControlsLeft = 318;
    const int voiceControlsWidth = getWidth() - voiceControlsLeft - 36;
    const int voiceCell = voiceControlsWidth / 5;
    for (int i = 0; i < 5; ++i)
    {
        const int index = 15 + i;
        const int centre = voiceControlsLeft + i * voiceCell + voiceCell / 2;
        labels[(size_t) index]->setBounds (centre - 43, 704, 86, 17);
        sliders[(size_t) index]->setBounds (centre - 46, 719, 92, 142);
    }

    labels[14]->setBounds (getWidth() - 185, 39, 74, 15);
    sliders[14]->setBounds (getWidth() - 190, 53, 166, 61);
    presetSelector.setBounds (690, 52, 180, 31);
    savePresetButton.setBounds (884, 52, 122, 31);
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
