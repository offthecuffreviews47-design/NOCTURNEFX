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

    constexpr std::array<const char*, 15> parameterIDs {
        "drive", "tone",
        "chorusRate", "chorusDepth", "chorusMix",
        "delayTime", "delayFeedback", "delayMix", "tapeSaturation", "tapeWow", "tapeFlutter",
        "reverbSize", "reverbDamping", "reverbMix",
        "output"
    };

    constexpr std::array<const char*, 15> parameterNames {
        "DRIVE", "TONE",
        "RATE", "DEPTH", "MIX",
        "TIME", "FEEDBACK", "MIX", "SATURATION", "WOW", "FLUTTER",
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
    juce::ColourGradient faceGradient (juce::Colour::fromRGB (55, 49, 64),
                                         centreX - radius, centreY - radius,
                                         juce::Colour::fromRGB (25, 27, 31),
                                         centreX + radius, centreY + radius, false);
    g.setGradientFill (faceGradient);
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
    g.setColour (violet.withAlpha (0.16f));
    g.strokePath (valueArc, juce::PathStrokeType (9.0f, juce::PathStrokeType::curved,
                                                  juce::PathStrokeType::rounded));
    g.setColour (violet);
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

    // Set the editor size only after all child controls exist. JUCE calls resized()
    // immediately from setSize(), so doing this earlier dereferences uncreated controls.
    setSize (1000, 590);
}

void NOCTURNEFXAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (background);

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
    g.setColour (violet.withAlpha (0.18f));
    g.drawHorizontalLine (97, 26.0f, 974.0f);

    g.setColour (violet);
    g.fillRoundedRectangle (31.0f, 31.0f, 4.0f, 48.0f, 2.0f);
    g.setColour (bright);
    g.setFont (juce::Font (juce::FontOptions (27.0f, juce::Font::bold)));
    g.drawText ("NOCTURNE FX", 48, 32, 330, 42, juce::Justification::left);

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
        g.setColour (violet.withAlpha (0.14f));
        g.fillRoundedRectangle (card.getX() + 10.0f, card.getY() + 12.0f, 8.0f, 29.0f, 4.0f);
        g.setColour (violet);
        g.fillRoundedRectangle (card.getX() + 13.0f, card.getY() + 17.0f, 3.0f, 19.0f, 1.5f);
        g.setColour (bright);
        g.setFont (juce::Font (juce::FontOptions (13.0f, juce::Font::bold)));
        g.drawText (titles[static_cast<size_t> (i)],
                    x + 25, top + 14, cardWidth - 38, 25, juce::Justification::left);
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

    // Master output strip.
    g.setColour (juce::Colour::fromRGB (24, 27, 28));
    g.fillRoundedRectangle (24.0f, 477.0f, static_cast<float> (getWidth() - 48), 91.0f, 7.0f);
    g.setColour (panelEdge);
    g.drawRoundedRectangle (24.0f, 477.0f, static_cast<float> (getWidth() - 48), 91.0f, 7.0f, 1.0f);
    g.setColour (violet);
    g.fillRoundedRectangle (39.0f, 493.0f, 3.0f, 56.0f, 1.5f);
    g.setColour (bright);
    g.setFont (juce::Font (juce::FontOptions (12.0f, juce::Font::bold)));
    g.drawText ("MASTER OUTPUT", 53, 493, 170, 20, juce::Justification::left);
    g.setColour (muted);
    g.setFont (juce::Font (juce::FontOptions (9.0f)));
    g.drawText ("FINAL LEVEL", 53, 515, 150, 18, juce::Justification::left);
    g.setColour (violet.withAlpha (0.18f));
    g.fillEllipse (getWidth() - 49.0f, 504.0f, 15.0f, 15.0f);
    g.setColour (violet);
    g.fillEllipse (getWidth() - 45.0f, 508.0f, 7.0f, 7.0f);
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

    labels[14]->setBounds (getWidth() - 185, 486, 82, 18);
    sliders[14]->setBounds (getWidth() - 185, 500, 82, 66);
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
    if (auto* p = audioProcessor.parameters.getParameter ("tapePingPong"))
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
