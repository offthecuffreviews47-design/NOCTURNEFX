#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <utility>
#include <cmath>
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

    constexpr std::array<const char*, 39> parameterIDs {
        "drive", "tone",
        "modulationAmount", "modulationSpeed", "chorusMix",
        "delayTime", "delayFeedback", "delayMix", "tapeSaturation", "tapeWow", "tapeFlutter",
        "reverbSize", "reverbDamping", "reverbMix",
        "output",
        "synthTune", "synthShape", "synthRate", "synthDepth", "synthMix",
        "bassMix", "combMix", "gateThreshold", "transientAmount", "bassDrive", "combTune", "gateHold",
        "flangerRate", "flangerDepth", "flangerFeedback", "flangerMix", "compressorAmount",
        "tremoloRate", "tremoloDepth", "eqLow", "eqMid", "eqHigh", "overdriveGain", "overdriveTone"
    };

    constexpr std::array<const char*, 39> parameterNames {
        "DRIVE", "TONE",
        "AMOUNT", "SPEED", "MIX",
        "TIME", "FEEDBACK", "MIX", "SATURATION", "WOW", "FLUTTER",
        "SIZE", "DAMPING", "MIX",
        "OUTPUT",
        "TUNE", "SHAPE", "LFO RATE", "LFO DEPTH", "MIX",
        "BASS MIX", "RESONATOR", "GATE", "PICK ATTACK", "BASS DRIVE", "RESONATOR TUNE", "GATE HOLD",
        "RATE", "DEPTH", "FEEDBACK", "MIX", "COMP AMOUNT",
        "RATE", "DEPTH", "LOW", "MID", "HIGH", "DRIVE", "TONE"
    };

    juce::Image boostWordmarkOpacity (juce::Image source, float alphaBoost)
    {
        if (! source.isValid())
            return source;
        auto enhanced = source.createCopy();
        for (int y = 0; y < enhanced.getHeight(); ++y)
            for (int x = 0; x < enhanced.getWidth(); ++x)
            {
                const auto pixel = enhanced.getPixelAt (x, y);
                if (pixel.getAlpha() == 0)
                    continue;
                enhanced.setPixelAt (x, y, juce::Colour::fromRGBA (
                    pixel.getRed(), pixel.getGreen(), pixel.getBlue(),
                    (juce::uint8) juce::jlimit (0, 255, juce::roundToInt (pixel.getAlpha() * alphaBoost))));
            }
        return enhanced;
    }

    juce::Image restoreCrescentLogoColour (juce::Image source, float alphaBoost)
    {
        if (! source.isValid())
            return source;
        auto enhanced = source.createCopy();
        const auto liftChannel = [] (int value, int lift)
        {
            return juce::jlimit (0, 255, value + lift + value / 3);
        };
        for (int y = 0; y < enhanced.getHeight(); ++y)
            for (int x = 0; x < enhanced.getWidth(); ++x)
            {
                const auto pixel = enhanced.getPixelAt (x, y);
                if (pixel.getAlpha() == 0)
                    continue;
                enhanced.setPixelAt (x, y, juce::Colour::fromRGBA (
                    (juce::uint8) liftChannel (pixel.getRed(), 12),
                    (juce::uint8) liftChannel (pixel.getGreen(), 3),
                    (juce::uint8) liftChannel (pixel.getBlue(), 28),
                    (juce::uint8) juce::jlimit (0, 255, juce::roundToInt (pixel.getAlpha() * alphaBoost))));
            }
        return enhanced;
    }

    std::shared_ptr<juce::Drawable> loadCachedSvg (const char* data, int size)
    {
        if (auto xml = juce::XmlDocument::parse (juce::String::fromUTF8 (data, size)))
            return std::shared_ptr<juce::Drawable> (juce::Drawable::createFromSVG (*xml).release());
        return {};
    }

    struct SharedArtworkCache
    {
        juce::Image knobOn, knobOff, dropdown, pageButtons, settings, savePreset, namLoader;
        juce::Image background, crescentLogo, wordmarkLogo;
        std::shared_ptr<juce::Drawable> switchSvg, backgroundSvg, sigilSvg, wordmarkSvg, panelTextureSvg, voiceTextureSvg;

        SharedArtworkCache()
        {
            knobOn = juce::ImageFileFormat::loadFrom (BinaryData::KnobOn_PNG, BinaryData::KnobOn_PNGSize);
            knobOff = juce::ImageFileFormat::loadFrom (BinaryData::KnobOff_PNG, BinaryData::KnobOff_PNGSize);
            dropdown = juce::ImageFileFormat::loadFrom (BinaryData::dropdown_PNG, BinaryData::dropdown_PNGSize);
            pageButtons = juce::ImageFileFormat::loadFrom (BinaryData::Buttons_PNG, BinaryData::Buttons_PNGSize);
            settings = juce::ImageFileFormat::loadFrom (BinaryData::Settings_PNG, BinaryData::Settings_PNGSize);
            savePreset = juce::ImageFileFormat::loadFrom (BinaryData::SavePreset_PNG, BinaryData::SavePreset_PNGSize);
            namLoader = juce::ImageFileFormat::loadFrom (BinaryData::NamLoader_PNG, BinaryData::NamLoader_PNGSize);
            background = juce::ImageFileFormat::loadFrom (BinaryData::NEWBG_JPG, BinaryData::NEWBG_JPGSize);
            crescentLogo = restoreCrescentLogoColour (juce::ImageFileFormat::loadFrom (BinaryData::Logo1_PNG, BinaryData::Logo1_PNGSize), 1.9f);
            wordmarkLogo = boostWordmarkOpacity (juce::ImageFileFormat::loadFrom (BinaryData::Logo2_PNG, BinaryData::Logo2_PNGSize), 2.1f);
            switchSvg = loadCachedSvg (BinaryData::NocturneSwitch_svg, BinaryData::NocturneSwitch_svgSize);
            backgroundSvg = loadCachedSvg (BinaryData::NocturneBackground_svg, BinaryData::NocturneBackground_svgSize);
            sigilSvg = loadCachedSvg (BinaryData::NocturneSigil_svg, BinaryData::NocturneSigil_svgSize);
            wordmarkSvg = loadCachedSvg (BinaryData::NocturneWordmark_svg, BinaryData::NocturneWordmark_svgSize);
            panelTextureSvg = loadCachedSvg (BinaryData::NocturnePanelTexture_svg, BinaryData::NocturnePanelTexture_svgSize);
            voiceTextureSvg = loadCachedSvg (BinaryData::NocturneVoiceTexture_svg, BinaryData::NocturneVoiceTexture_svgSize);
        }
    };

    SharedArtworkCache& getSharedArtwork()
    {
        static SharedArtworkCache cache;
        return cache;
    }

    void applyFactoryPresetBaseline (juce::AudioProcessorValueTreeState& parameters)
    {
        // Built-in presets recall a complete, predictable effects setup instead
        // of inheriting hidden switch and modulation states from the last preset.
        static constexpr std::array<std::pair<const char*, float>, 34> values {{
            { "preampBypass", 1.0f }, { "flangerBypass", 1.0f }, { "tremoloBypass", 1.0f },
            { "eqBypass", 1.0f }, { "compressorBypass", 1.0f }, { "overdriveBypass", 1.0f },
            { "voiceBypass", 1.0f }, { "synthMix", 0.0f },
            { "bassMode", 0.0f }, { "bassMix", 0.0f }, { "bassDrive", 0.0f },
            { "combMode", 0.0f }, { "combMix", 0.0f },
            { "heavyEnabled", 0.0f }, { "heavyAmpBypass", 1.0f },
            { "heavyFuzzBypass", 1.0f }, { "heavyCabinetBypass", 1.0f },
            { "freezeEnabled", 0.0f }, { "cassetteMode", 0.0f }, { "tapePingPong", 0.0f },
            { "cabinetIrEnabled", 0.0f }, { "namModelEnabled", 0.0f },
            { "modulationLink", 0.0f }, { "modulationAmount", 0.25f },
            { "modulationSpeed", 0.5f }, { "modulationCharacter", 0.0f },
            { "modulationTarget", 4.0f }, { "delayCharacter", 2.0f },
            { "spaceCharacter", 0.0f }, { "reverbType", 3.0f },
            { "cabinetMode", 0.0f }, { "spaceTailMode", 0.0f },
            { "preampVoice", 1.0f }, { "duckMode", 0.0f }
        }};
        for (const auto& setting : values)
            if (auto* parameter = parameters.getParameter (setting.first))
                parameter->setValueNotifyingHost (parameter->convertTo0to1 (setting.second));
    }
}

NocturneLookAndFeel::NocturneLookAndFeel (juce::AudioProcessorValueTreeState& state)
    : parameterState (state)
{
    auto& artwork = getSharedArtwork();
    knobOnImage = artwork.knobOn;
    knobOffImage = artwork.knobOff;
    dropDownImage = artwork.dropdown;
    pageButtonImage = artwork.pageButtons;
    settingsImage = artwork.settings;
    savePresetImage = artwork.savePreset;
    namLoaderImage = artwork.namLoader;
    switchArtwork = artwork.switchSvg;
    setColour (juce::Slider::textBoxTextColourId, bright);
    setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour::fromRGB (20, 22, 23));
    setColour (juce::Slider::textBoxOutlineColourId, panelEdge);
    setColour (juce::Label::textColourId, muted);
}


void NocturneLookAndFeel::drawButtonBackground (juce::Graphics& g, juce::Button& button,
                                                 const juce::Colour&, bool highlighted, bool down)
{
    auto r = button.getLocalBounds().toFloat().reduced (1.0f);
    if (button.getProperties().contains ("settingsArtworkButton") && settingsImage.isValid())
    {
        g.drawImage (settingsImage, r, juce::RectanglePlacement::centred);
        return;
    }
    if (button.getProperties().contains ("savePresetArtworkButton") && savePresetImage.isValid())
    {
        g.drawImage (savePresetImage, r, juce::RectanglePlacement::centred);
        return;
    }
    if (button.getProperties().contains ("namLoaderArtworkButton") && namLoaderImage.isValid())
    {
        g.drawImage (namLoaderImage, r, juce::RectanglePlacement::centred);
        return;
    }
    if (button.getProperties().contains ("pageArtworkButton") && pageButtonImage.isValid())
    {
        // Keep the page-navigation artwork behind the label and fit it to each button.
        g.drawImage (pageButtonImage, r, juce::RectanglePlacement::stretchToFit);
        if (button.getToggleState())
        {
            g.setColour (juce::Colour::fromRGB (174, 112, 255).withAlpha (0.12f));
            g.fillRect (r);
        }
        return;
    }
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
    if (switchArtwork != nullptr)
        switchArtwork->drawWithin (g, r, juce::RectanglePlacement::stretchToFit, 1.0f);
    g.setColour (lamp.withAlpha (active ? 0.22f : 0.10f));
    g.fillEllipse (r.getRight() - 14.0f, r.getCentreY() - 5.0f, 10.0f, 10.0f);
    g.setColour (lamp);
    g.fillEllipse (r.getRight() - 11.0f, r.getCentreY() - 2.0f, 4.0f, 4.0f);
    g.setColour (active ? juce::Colour::fromRGB (247, 228, 255)
                        : juce::Colour::fromRGB (159, 153, 174));
    g.drawLine (r.getX() + 6.0f, r.getBottom() - 2.0f,
                r.getRight() - 6.0f, r.getBottom() - 2.0f, 0.7f);
}
void NocturneLookAndFeel::drawButtonText (juce::Graphics& g, juce::TextButton& button,
                                               bool highlighted, bool down)
{
    if (button.getProperties().contains ("settingsArtworkButton")
        || button.getProperties().contains ("savePresetArtworkButton"))
        return;
    if (button.getProperties().contains ("pageArtworkButton"))
    {
        const bool active = button.getToggleState();
        g.setColour (active ? juce::Colour::fromRGB (245, 226, 255)
                            : juce::Colour::fromRGB (191, 183, 204));
        g.setFont (juce::Font (juce::FontOptions ("Copperplate", 11.0f,
                                                   (active || highlighted || down) ? juce::Font::bold
                                                                                   : juce::Font::plain)));
        g.drawFittedText (button.getButtonText(), button.getLocalBounds().reduced (8, 2),
                          juce::Justification::centred, 1);
        return;
    }
    juce::LookAndFeel_V4::drawButtonText (g, button, highlighted, down);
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

juce::Font NocturneLookAndFeel::getComboBoxFont (juce::ComboBox&)
{
    // Keep selector text visually balanced with the taller artwork.
    return juce::Font (juce::FontOptions ("Copperplate", 11.5f, juce::Font::bold));
}

void NocturneLookAndFeel::positionComboBoxText (juce::ComboBox& box, juce::Label& label)
{
    // Keep the current value centered in the artwork while reserving equal
    // space at both ends for the outer frame and dropdown arrow.
    label.setBounds (24, 1, juce::jmax (1, box.getWidth() - 48), juce::jmax (1, box.getHeight() - 2));
    label.setJustificationType (juce::Justification::centred);
}

void NocturneLookAndFeel::drawComboBox (juce::Graphics& g, int width, int height, bool isButtonDown,
                                          int buttonX, int buttonY, int buttonW, int buttonH,
                                          juce::ComboBox& box)
{
    auto bounds = juce::Rectangle<float> (0.0f, 0.0f, (float) width, (float) height);

    // Use the supplied artwork for the closed selector itself, not the popup menu.
    if (dropDownImage.isValid())
        g.drawImage (dropDownImage, bounds, juce::RectanglePlacement::stretchToFit);
    else
    {
        auto face = bounds.reduced (1.0f);
        g.setColour (juce::Colour::fromRGB (3, 4, 9));
        g.fillRoundedRectangle (bounds, 4.5f);
        juce::ColourGradient gradient (isButtonDown ? juce::Colour::fromRGB (55, 35, 75)
                                                    : juce::Colour::fromRGB (39, 39, 51),
                                       face.getX(), face.getY(),
                                       juce::Colour::fromRGB (13, 15, 23),
                                       face.getRight(), face.getBottom(), false);
        g.setGradientFill (gradient);
        g.fillRoundedRectangle (face, 3.5f);
        g.setColour (juce::Colour::fromRGB (174, 112, 255).withAlpha (isButtonDown ? 0.82f : 0.48f));
        g.drawRoundedRectangle (face, 3.5f, 1.0f);
        g.setColour (juce::Colour::fromRGB (207, 160, 255).withAlpha (0.22f));
        g.drawHorizontalLine (2.0f, face.getX() + 5.0f, face.getRight() - 5.0f);
    }

    juce::Path arrow;
    const float cx = (float) buttonX + (float) buttonW * 0.5f;
    const float cy = (float) buttonY + (float) buttonH * 0.5f;
    arrow.addTriangle (cx - 4.0f, cy - 2.0f, cx + 4.0f, cy - 2.0f, cx, cy + 3.0f);
    g.setColour (juce::Colour::fromRGB (207, 160, 255));
    g.fillPath (arrow);
    juce::ignoreUnused (box);
}

// Keep the opened item list separate from the selector artwork.
void NocturneLookAndFeel::drawPopupMenuBackground (juce::Graphics& g, int width, int height)
{
    const juce::Rectangle<float> bounds (0.0f, 0.0f, (float) width, (float) height);
    g.setColour (juce::Colour::fromRGB (17, 19, 24));
    g.fillRoundedRectangle (bounds, 5.0f);
    g.setColour (juce::Colour::fromRGB (174, 112, 255).withAlpha (0.55f));
    g.drawRoundedRectangle (bounds.reduced (0.7f), 5.0f, 1.2f);
}

void NocturneLookAndFeel::drawPopupMenuItem (juce::Graphics& g, const juce::Rectangle<int>& area,
                                               bool isSeparator, bool isActive, bool isHighlighted,
                                               bool isTicked, bool hasSubMenu, const juce::String& text,
                                               const juce::String& shortcutKeyText,
                                               const juce::Drawable* icon, const juce::Colour* textColour)
{
    if (isSeparator)
    {
        g.setColour (juce::Colour::fromRGB (174, 112, 255).withAlpha (0.30f));
        g.drawHorizontalLine (area.getCentreY(), (float) area.getX() + 10.0f,
                              (float) area.getRight() - 10.0f);
        return;
    }

    if (isHighlighted && isActive)
    {
        g.setColour (juce::Colour::fromRGB (174, 112, 255).withAlpha (0.22f));
        g.fillRoundedRectangle (area.toFloat().reduced (3.0f, 1.0f), 3.0f);
        g.setColour (juce::Colour::fromRGB (207, 160, 255).withAlpha (0.65f));
        g.drawRoundedRectangle (area.toFloat().reduced (3.0f, 1.0f), 3.0f, 0.8f);
    }

    const auto ink = isActive ? juce::Colour::fromRGB (235, 228, 245)
                              : juce::Colour::fromRGB (116, 111, 126);
    g.setColour (textColour != nullptr ? *textColour : ink);
    g.setFont (juce::Font (juce::FontOptions ("Copperplate", 11.5f, juce::Font::bold)));
    auto textArea = area.reduced (13, 0);
    if (icon != nullptr)
        icon->drawWithin (g, juce::Rectangle<float> ((float) textArea.getX(), (float) textArea.getY() + 4.0f,
                                                       16.0f, (float) textArea.getHeight() - 8.0f),
                          juce::RectanglePlacement::centred, 1.0f);
    if (isTicked)
    {
        g.setColour (juce::Colour::fromRGB (207, 160, 255));
        g.fillEllipse ((float) textArea.getX(), (float) area.getCentreY() - 2.5f, 5.0f, 5.0f);
        textArea.removeFromLeft (13);
    }
    g.setColour (isActive ? juce::Colour::fromRGB (239, 231, 248)
                          : juce::Colour::fromRGB (125, 119, 137));
    g.drawFittedText (text, textArea, juce::Justification::centredLeft, 1);
    if (shortcutKeyText.isNotEmpty())
    {
        g.setColour (juce::Colour::fromRGB (151, 139, 170));
        g.drawText (shortcutKeyText, area.reduced (12, 0), juce::Justification::centredRight, false);
    }
    if (hasSubMenu)
    {
        juce::Path arrow;
        const float x = (float) area.getRight() - 13.0f;
        const float y = (float) area.getCentreY();
        arrow.addTriangle (x - 2.0f, y - 4.0f, x - 2.0f, y + 4.0f, x + 3.0f, y);
        g.setColour (juce::Colour::fromRGB (207, 160, 255));
        g.fillPath (arrow);
    }
}

void NocturneLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                             float sliderPos, float rotaryStartAngle,
                                             float rotaryEndAngle, juce::Slider& slider)
{
    const float knobScale = slider.getProperties().getWithDefault ("knobScale", 1.0f);
    const float size = juce::jmin (76.0f, static_cast<float> (width) - 4.0f) * knobScale;
    const float cx = static_cast<float> (x) + static_cast<float> (width) * 0.5f;
    const float cy = static_cast<float> (y) + size * 0.5f + 5.0f;
    const float radius = size * 0.5f;
    // Keep the indicator arc inside the slider's horizontal paint bounds.
    // The older radius + 4 px track plus a 7 px glow was clipped on the
    // narrow 56/68 px controls used by the Effects page.
    const float arcRadius = juce::jmax (1.0f, juce::jmin (radius + 4.0f,
                                                          static_cast<float> (width) * 0.5f - 4.0f));
    const float angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    bool bypassed = false;
    const auto bypassID = slider.getProperties()["bypassParameterID"].toString();
    if (bypassID.isNotEmpty())
        if (auto* bypass = parameterState.getRawParameterValue (bypassID))
            bypassed = bypass->load (std::memory_order_relaxed) >= 0.5f;

    const auto& knobImage = bypassed ? knobOffImage : knobOnImage;
    if (knobImage.isValid())
    {
        const float scale = size / static_cast<float> (juce::jmax (knobImage.getWidth(), knobImage.getHeight()));
        const auto transform = juce::AffineTransform::translation (-knobImage.getWidth() * 0.5f,
                                                                     -knobImage.getHeight() * 0.5f)
                                   .scaled (scale)
                                   .rotated (angle)
                                   .translated (cx, cy);
        g.drawImageTransformed (knobImage, transform, false);
    }

    juce::Path track;
    track.addCentredArc (cx, cy, arcRadius, arcRadius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour (juce::Colour::fromRGB (62, 56, 76));
    g.strokePath (track, juce::PathStrokeType (2.4f));
    juce::Path active;
    active.addCentredArc (cx, cy, arcRadius, arcRadius, 0.0f, rotaryStartAngle, angle, true);
    g.setColour (juce::Colour::fromRGB (174, 112, 255).withAlpha (0.25f));
    g.strokePath (active, juce::PathStrokeType (7.0f));
    g.setColour (juce::Colour::fromRGB (207, 160, 255));
    g.strokePath (active, juce::PathStrokeType (2.0f));
}
NOCTURNEFXAudioProcessorEditor::~NOCTURNEFXAudioProcessorEditor()
{
    stopTimer();
#if defined(__x86_64__) && JUCE_MAC
    audioProcessor.tunerAnalysisEnabled.store (false, std::memory_order_relaxed);
#endif
    setLookAndFeel (nullptr);
}

NOCTURNEFXAudioProcessorEditor::NOCTURNEFXAudioProcessorEditor (NOCTURNEFXAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p), nocturneLookAndFeel (p.parameters), tooltipWindow (this, 500)
{
    setLookAndFeel (&nocturneLookAndFeel);
    startTimerHz (24);
    // Reuse decoded and enhanced artwork across editor instances; avoid repeated PNG/SVG parsing.
    auto& artwork = getSharedArtwork();
    mainBackgroundImage = artwork.background;
    crescentLogoImage = artwork.crescentLogo;
    nocturneWordmarkImage = artwork.wordmarkLogo;
    backgroundArtwork = artwork.backgroundSvg;
    sigilArtwork = artwork.sigilSvg;
    wordmarkArtwork = artwork.wordmarkSvg;
    panelTextureArtwork = artwork.panelTextureSvg;
    voiceTextureArtwork = artwork.voiceTextureSvg;
#if JUCE_WINDOWS
    // Windows user presets live at:
    // C:\\Users\\<username>\\Program Data\\NOCTURNEFX\\Presets
    presetFolder = juce::File::getSpecialLocation (juce::File::userHomeDirectory)
                       .getChildFile ("Program Data").getChildFile ("NOCTURNEFX")
                       .getChildFile ("Presets");
#else
    // Keep the existing macOS user preset location unchanged.
    presetFolder = juce::File::getSpecialLocation (juce::File::userHomeDirectory)
                       .getChildFile ("Library").getChildFile ("Audio").getChildFile ("Presets")
                       .getChildFile ("Nocturne");
#endif
    // Create the platform-specific preset directory when the plugin UI opens,
    // so users have a ready-made destination for manually installed XML presets.
    presetFolder.createDirectory();
    presetFolder.getChildFile ("Bass").createDirectory();
    presetFolder.getChildFile ("Heavy").createDirectory();
    presetFolder.getChildFile ("Expansion Packs").createDirectory();
    refreshPresetList();
    presetSelector.onChange = [this]
    {
        if (changingPresetList) return;
        const int id = presetSelector.getSelectedId();
        if (id >= 1 && id <= 9)
            loadFactoryPreset (id - 1);
        else if (id >= 20 && id <= 24)
            loadBassPreset (id - 20);
        else if (id >= 1000)
        {
            const int index = id - 1000;
            if (juce::isPositiveAndBelow (index, static_cast<int> (presetFiles.size())))
            {
                auto xml = juce::XmlDocument::parse (presetFiles[static_cast<size_t> (index)]);
                if (xml != nullptr && xml->hasTagName ("PARAMETERS"))
                {
                    audioProcessor.parameters.replaceState (juce::ValueTree::fromXml (*xml));
                    audioProcessor.restoreAuxiliaryAssetsFromState();
                    cabinetIrNameLabel.setText (audioProcessor.getCabinetImpulseResponseName(), juce::dontSendNotification);
                    namModelNameLabel.setText (audioProcessor.getNamModelName(), juce::dontSendNotification);
                    factoryIrSelector.setSelectedId (audioProcessor.getFactoryCabinetImpulseResponseIndex() >= 0
                        ? audioProcessor.getFactoryCabinetImpulseResponseIndex() + 2 : 1, juce::dontSendNotification);
                }
            }
        }
    };
#if JucePlugin_Build_Standalone
    exitStandaloneButton.setTooltip ("Close the NOCTURNE FX window.");
    exitStandaloneButton.onClick = [this]
    {
        // Never send an application-wide quit request from a hosted plugin:
        // the host owns the process and that would close the entire DAW.
        if (juce::JUCEApplicationBase::isStandaloneApp())
            juce::JUCEApplicationBase::quit();
        else if (auto* topLevel = getTopLevelComponent())
            topLevel->setVisible (false);
    };
    addAndMakeVisible (exitStandaloneButton);
#endif
    savePresetButton.getProperties().set ("savePresetArtworkButton", true);
    savePresetButton.setTooltip ("Save the current plugin settings as a user preset.");
    settingsPageButton.setTooltip ("Open plugin settings and instrument configuration.");
    savePresetButton.onClick = [this] { saveUserPreset(); };
    settingsPageButton.getProperties().set ("settingsArtworkButton", true);
    settingsPageButton.onClick = [this] { setPage (3); };
    presetSelector.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (presetSelector);
        factoryIrSelector.addItem ("NO FACTORY IR", 1);
    factoryIrSelector.addItem ("Vintage 4x12", 2);
    factoryIrSelector.addItem ("Modern 4x12", 3);
    factoryIrSelector.addItem ("Doom 4x12", 4);
    factoryIrSelector.addItem ("Open Back 2x12", 5);
    factoryIrSelector.addItem ("Fuzz Wall", 6);
    factoryIrSelector.setSelectedId (audioProcessor.getFactoryCabinetImpulseResponseIndex() >= 0
        ? audioProcessor.getFactoryCabinetImpulseResponseIndex() + 2 : 1, juce::dontSendNotification);
    factoryIrSelector.setTooltip ("Choose one of the five original NOCTURNE cabinet impulse responses. User WAV imports remain available separately.");
    factoryIrSelector.onChange = [this]
    {
        const int selected = factoryIrSelector.getSelectedId();
        if (selected >= 2 && audioProcessor.loadFactoryCabinetImpulseResponse (selected - 2))
        {
            cabinetIrNameLabel.setText (audioProcessor.getCabinetImpulseResponseName(), juce::dontSendNotification);
            cabinetIrEnabledButton.setToggleState (true, juce::sendNotification);
        }
        else if (selected == 1)
            cabinetIrEnabledButton.setToggleState (false, juce::sendNotification);
    };
    factoryIrSelector.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (factoryIrSelector);
    importCabinetIrButton.setTooltip ("Import a mono or stereo WAV cabinet impulse response into your NOCTURNEFX user library.");
    importCabinetIrButton.onClick = [this]
    {
        auto chooser = std::make_shared<juce::FileChooser> ("Choose cabinet impulse response", juce::File(), "*.wav");
        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this, chooser] (const juce::FileChooser& result)
            {
                const auto selected = result.getResult();
                if (selected == juce::File()) return;
                auto folder = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                    .getChildFile ("NOCTURNEFX").getChildFile ("IRs");
                if (folder.createDirectory().failed())
                {
                    juce::AlertWindow::showMessageBoxAsync (juce::AlertWindow::WarningIcon, "NOCTURNE FX", "Could not create your user IR folder.");
                    return;
                }
                auto destination = folder.getChildFile (selected.getFileName());
                if (selected.getFullPathName() != destination.getFullPathName() && ! selected.copyFileTo (destination))
                {
                    juce::AlertWindow::showMessageBoxAsync (juce::AlertWindow::WarningIcon, "NOCTURNE FX", "The IR could not be copied into your user library.");
                    return;
                }
                if (! audioProcessor.loadCabinetImpulseResponse (destination))
                {
                    juce::AlertWindow::showMessageBoxAsync (juce::AlertWindow::WarningIcon, "NOCTURNE FX", "That WAV file could not be loaded as an impulse response.");
                    return;
                }
                factoryIrSelector.setSelectedId (1, juce::dontSendNotification);
                cabinetIrNameLabel.setText (audioProcessor.getCabinetImpulseResponseName(), juce::dontSendNotification);
                cabinetIrEnabledButton.setToggleState (true, juce::sendNotification);
            });
    };
    cabinetIrEnabledButton.setClickingTogglesState (true);
    cabinetIrEnabledButton.setTooltip ("Enable or bypass the imported cabinet impulse response.");
    cabinetIrEnabledAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>
        (audioProcessor.parameters, "cabinetIrEnabled", cabinetIrEnabledButton);
    cabinetIrEnabledButton.onClick = [this] { cabinetIrEnabledButton.setButtonText (cabinetIrEnabledButton.getToggleState() ? "USER IR ON" : "USER IR OFF"); };
    cabinetIrNameLabel.setText (audioProcessor.getCabinetImpulseResponseName(), juce::dontSendNotification);
    cabinetIrNameLabel.setJustificationType (juce::Justification::centredLeft);
    cabinetIrNameLabel.setColour (juce::Label::textColourId, muted);
    addAndMakeVisible (importCabinetIrButton);
    addAndMakeVisible (cabinetIrEnabledButton);
    addAndMakeVisible (cabinetIrNameLabel);
    importNamModelButton.setTooltip ("Load a Neural Amp Modeler .nam capture. The model is used as the Heavy section's amp stage when enabled.");
    importNamModelButton.onClick = [this]
    {
        auto chooser = std::make_shared<juce::FileChooser> ("Choose NAM amp capture", juce::File(), "*.nam");
        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this, chooser] (const juce::FileChooser& result)
            {
                const auto selected = result.getResult();
                if (selected == juce::File()) return;
                auto folder = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                    .getChildFile ("NOCTURNEFX").getChildFile ("NAM");
                if (folder.createDirectory().failed())
                {
                    juce::AlertWindow::showMessageBoxAsync (juce::AlertWindow::WarningIcon, "NOCTURNE FX", "Could not create your user NAM model folder.");
                    return;
                }
                auto destination = folder.getChildFile (selected.getFileName());
                if (selected.getFullPathName() != destination.getFullPathName() && ! selected.copyFileTo (destination))
                {
                    juce::AlertWindow::showMessageBoxAsync (juce::AlertWindow::WarningIcon, "NOCTURNE FX", "The NAM capture could not be copied into your user library.");
                    return;
                }
                if (! audioProcessor.loadNamModel (destination))
                {
                    juce::AlertWindow::showMessageBoxAsync (juce::AlertWindow::WarningIcon, "NOCTURNE FX",
                        audioProcessor.getNamModelLoadError());
                    return;
                }
                namModelNameLabel.setText (audioProcessor.getNamModelName(), juce::dontSendNotification);
                namModelEnabledButton.setToggleState (true, juce::sendNotification);
            });
    };
    namModelEnabledButton.setClickingTogglesState (true);
    namModelEnabledButton.setTooltip ("When enabled, the loaded NAM capture replaces the built-in Heavy amp stage. Turn on Heavy Master and AMP on the Heavy page to hear it; Heavy fuzz and cabinet controls remain available.");
    namModelEnabledAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>
        (audioProcessor.parameters, "namModelEnabled", namModelEnabledButton);
    namModelEnabledButton.onClick = [this] { namModelEnabledButton.setButtonText (namModelEnabledButton.getToggleState() ? "NAM AMP ON" : "NAM AMP OFF"); };
    namModelNameLabel.setText (audioProcessor.getNamModelName(), juce::dontSendNotification);
    namModelNameLabel.setJustificationType (juce::Justification::centredLeft);
    namModelNameLabel.setColour (juce::Label::textColourId, muted);
    addAndMakeVisible (importNamModelButton);
    addAndMakeVisible (namModelEnabledButton);
    addAndMakeVisible (namModelNameLabel);
    namLoaderArtworkButton.getProperties().set ("namLoaderArtworkButton", true);
    namLoaderArtworkButton.setTooltip ("Open the dedicated NAM profile page to load and manage your own Neural Amp Modeler captures.");
    namLoaderArtworkButton.onClick = [this] { setPage (5); };
    namLoaderLinkLabel.setText ("Load Your Own Profiles", juce::dontSendNotification);
    namLoaderLinkLabel.setJustificationType (juce::Justification::centredLeft);
    namLoaderLinkLabel.setFont (juce::Font (juce::FontOptions ("Copperplate", 13.0f, juce::Font::bold)));
    namLoaderLinkLabel.setColour (juce::Label::textColourId, bright);
    namLoaderLinkLabel.setTooltip ("Open the dedicated NAM profile page.");
    addAndMakeVisible (namLoaderArtworkButton);
    addAndMakeVisible (namLoaderLinkLabel);
    addAndMakeVisible (savePresetButton);
    addAndMakeVisible (settingsPageButton);
    effectsPageButton.getProperties().set ("pageArtworkButton", true);
    effectsPageButton.setTooltip ("Open the effects page: Drive, modulation, tape echo and reverb.");
    voicePageButton.getProperties().set ("pageArtworkButton", true);
    voicePageButton.setTooltip ("Open the six-module audio modulation matrix.");
    tonePageButton.getProperties().set ("pageArtworkButton", true);
    tonePageButton.setTooltip ("Open the tone page for compressor, tremolo, EQ and pick attack.");
    heavyPageButton.getProperties().set ("pageArtworkButton", true);
    heavyPageButton.setTooltip ("Open the dedicated high-gain amp, fuzz, cabinet and doom-shaping page.");
    effectsPageButton.setClickingTogglesState (false);
    voicePageButton.setClickingTogglesState (false);
    effectsPageButton.onClick = [this] { setPage (0); };
    voicePageButton.onClick = [this] { setPage (1); };
    tonePageButton.setClickingTogglesState (false);
    tonePageButton.onClick = [this] { setPage (2); };
    heavyPageButton.setClickingTogglesState (false);
    heavyPageButton.onClick = [this] { setPage (4); };
    addAndMakeVisible (effectsPageButton);
    addAndMakeVisible (voicePageButton);
    addAndMakeVisible (tonePageButton);
    addAndMakeVisible (heavyPageButton);
#if defined(__x86_64__) && JUCE_MAC
    tunerButton.onClick = [this] { tunerOpen = ! tunerOpen; audioProcessor.tunerAnalysisEnabled.store (tunerOpen, std::memory_order_relaxed); tunerButton.setButtonText (tunerOpen ? "CLOSE TUNER" : "OPEN TUNER"); resized(); repaint(); };
    tunerButton.setTooltip ("Open the chromatic guitar tuner.");
    addAndMakeVisible (tunerButton);
#endif

    for (int i = 0; i < parameterCount; ++i)
    {
        sliders[static_cast<size_t> (i)] = std::make_unique<juce::Slider>();
        auto& slider = *sliders[static_cast<size_t> (i)];
        slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        static const std::array<const char*, 39> knobBypassIDs {
            "", "", "chorusBypass", "chorusBypass", "chorusBypass",
            "delayBypass", "delayBypass", "delayBypass", "delayBypass", "delayBypass", "delayBypass",
            "spaceBypass", "spaceBypass", "spaceBypass", "",
            "voiceBypass", "voiceBypass", "voiceBypass", "voiceBypass", "voiceBypass",
            "voiceBypass", "voiceBypass", "voiceBypass", "", "voiceBypass", "voiceBypass", "voiceBypass",
            "flangerBypass", "flangerBypass", "flangerBypass", "flangerBypass", "compressorBypass",
            "tremoloBypass", "tremoloBypass", "eqBypass", "eqBypass", "eqBypass", "overdriveBypass", "overdriveBypass"
        };
        slider.getProperties().set ("bypassParameterID", knobBypassIDs[static_cast<size_t> (i)]);
        slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, (i >= 27 || i == 23) ? 52 : 68, 20);
        slider.setColour (juce::Slider::textBoxTextColourId, bright);
        slider.setNumDecimalPlacesToDisplay (i == 5 || i == 11 || i == 15 ? 0 : 2);
        addAndMakeVisible (slider);

        labels[static_cast<size_t> (i)] = std::make_unique<juce::Label>();
        auto& label = *labels[static_cast<size_t> (i)];
        label.setText (parameterNames[static_cast<size_t> (i)], juce::dontSendNotification);
        label.setJustificationType (juce::Justification::centred);
        label.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
        const auto labelColour = i < 14 ? juce::Colour::fromRGB (190, 184, 202) : muted;
        label.setColour (juce::Label::textColourId, labelColour);
        addAndMakeVisible (label);

        attachments[static_cast<size_t> (i)] =
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>
                (audioProcessor.parameters, parameterIDs[static_cast<size_t> (i)], slider);
    }

    const std::array<const char*, 8> bypassIDs {
        "preampBypass", "chorusBypass", "flangerBypass", "delayBypass", "spaceBypass",
        "tremoloBypass", "eqBypass", "overdriveBypass"
    };
    for (int i = 0; i < 8; ++i)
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
        const juce::String bypassID (bypassIDs[static_cast<size_t> (i)]);
        button.onClick = [this, i, bypassID]
        {
            auto& b = *bypassButtons[static_cast<size_t> (i)];
            b.setButtonText (b.getToggleState() ? "BYPASS" : "ACTIVE");
            refreshKnobArtworkForBypass (bypassID);
        };
        button.setButtonText (button.getToggleState() ? "BYPASS" : "ACTIVE");
    }

    compressorButton.setClickingTogglesState (true);
    compressorButton.setTooltip ("Turn the compressor on or off.");
    compressorButton.setColour (juce::ToggleButton::textColourId, bright);
    compressorButton.setColour (juce::ToggleButton::tickColourId, violet);
    compressorButton.setColour (juce::ToggleButton::tickDisabledColourId, panelEdge);
    addAndMakeVisible (compressorButton);
    compressorAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>
        (audioProcessor.parameters, "compressorBypass", compressorButton);
    compressorButton.onClick = [this]
    {
        compressorButton.setButtonText (compressorButton.getToggleState() ? "COMP OFF" : "COMP ON");
        refreshKnobArtworkForBypass ("compressorBypass");
    };
    compressorButton.setButtonText (compressorButton.getToggleState() ? "COMP OFF" : "COMP ON");

    pingPongButton.setClickingTogglesState (true);
    pingPongButton.setColour (juce::ToggleButton::textColourId, bright);
    pingPongButton.setColour (juce::ToggleButton::tickColourId, violet);
    pingPongButton.setColour (juce::ToggleButton::tickDisabledColourId, panelEdge);
    addAndMakeVisible (pingPongButton);
    pingPongAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>
        (audioProcessor.parameters, "tapePingPong", pingPongButton);

    const std::array<juce::String, 6> selectorIDs { "preampVoice", "bassMode", "combMode", "spaceTailMode", "cabinetMode", "modulationLink" };
    const std::array<juce::StringArray, 6> selectorItems {
        juce::StringArray { "Neutral", "Solid-State", "BBD Dark" },
        juce::StringArray { "Bass VI Off", "Octave Down" },
        juce::StringArray { "Resonator Off", "Root", "Fifth", "Octave", "Manual" },
        juce::StringArray { "Standard", "Gated", "Reverse Bloom" },
        juce::StringArray { "Cab Off", "Solid-State 2x12", "Dark 4x12", "Lo-Fi Radio" },
        juce::StringArray { "Mod Link Off", "Subtle", "Strong" }
    };
    for (int i = 0; i < 6; ++i)
    {
        modeSelectors[static_cast<size_t> (i)] = std::make_unique<juce::ComboBox>();
        auto& selector = *modeSelectors[static_cast<size_t> (i)];
        selector.addItemList (selectorItems[static_cast<size_t> (i)], 1);
        selector.setJustificationType (juce::Justification::centred);
        selector.setSelectedItemIndex (0, juce::dontSendNotification);
        addAndMakeVisible (selector);
        modeAttachments[static_cast<size_t> (i)] = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
            (audioProcessor.parameters, selectorIDs[static_cast<size_t> (i)], selector);
    }

    reverbTypeSelector.addItemList (juce::StringArray { "Room", "Chamber", "Plate", "Hall", "Cathedral", "Dark Hall", "Spring", "Ambience" }, 1);
    reverbTypeSelector.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (reverbTypeSelector);
    reverbTypeLabel.setText ("REVERB TYPE", juce::dontSendNotification);
    reverbTypeLabel.setJustificationType (juce::Justification::centredLeft);
    reverbTypeLabel.setColour (juce::Label::textColourId, muted);
    reverbTypeLabel.setFont (juce::Font (juce::FontOptions (9.0f, juce::Font::bold)));
    addAndMakeVisible (reverbTypeLabel);
    reverbTypeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
        (audioProcessor.parameters, "reverbType", reverbTypeSelector);

    // Dedicated macro modulation controls live in the Chorus bay.
    modulationCharacterSelector.addItemList (juce::StringArray { "Smooth", "Vintage", "Unstable", "Warped", "Random" }, 1);
    modulationTargetSelector.addItemList (juce::StringArray { "Chorus", "Delay", "Reverb", "Filter", "Combined" }, 1);
    modulationCharacterSelector.setJustificationType (juce::Justification::centred);
    modulationTargetSelector.setJustificationType (juce::Justification::centred);
    addAndMakeVisible (modulationCharacterSelector);
    addAndMakeVisible (modulationTargetSelector);
    modulationCharacterLabel.setText ("CHARACTER", juce::dontSendNotification);
    modulationTargetLabel.setText ("TARGET", juce::dontSendNotification);
    modulationCharacterLabel.setJustificationType (juce::Justification::centredLeft);
    modulationTargetLabel.setJustificationType (juce::Justification::centredLeft);
    modulationCharacterLabel.setColour (juce::Label::textColourId, muted);
    modulationTargetLabel.setColour (juce::Label::textColourId, muted);
    modulationCharacterLabel.setFont (juce::Font (juce::FontOptions (9.0f, juce::Font::bold)));
    modulationTargetLabel.setFont (juce::Font (juce::FontOptions (9.0f, juce::Font::bold)));
    addAndMakeVisible (modulationCharacterLabel);
    addAndMakeVisible (modulationTargetLabel);
    modulationCharacterAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
        (audioProcessor.parameters, "modulationCharacter", modulationCharacterSelector);
    modulationTargetAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
        (audioProcessor.parameters, "modulationTarget", modulationTargetSelector);
    addAndMakeVisible (freezeButton);
    addAndMakeVisible (cassetteButton);
    freezeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (audioProcessor.parameters, "freezeEnabled", freezeButton);
    cassetteAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (audioProcessor.parameters, "cassetteMode", cassetteButton);
    voiceBypassButton.setClickingTogglesState (true);
    voiceBypassButton.setColour (juce::ToggleButton::textColourId, bright);
    voiceBypassButton.setColour (juce::ToggleButton::tickColourId, violet);
    voiceBypassButton.setColour (juce::ToggleButton::tickDisabledColourId, panelEdge);
    addAndMakeVisible (voiceBypassButton);
#if defined(__x86_64__) && JUCE_MAC
    voicePresetSelector.addItemList (juce::StringArray { "CUSTOM", "SUB DRONE", "BROKEN PA", "GHOST CHOIR", "TAPE GATE" }, 1);
    voicePresetSelector.setJustificationType (juce::Justification::centred);
    voicePresetSelector.setTooltip ("Load a starting sound for the selected voice engine.");
    addAndMakeVisible (voicePresetSelector);
    voicePresetSelector.onChange = [this]
    {
        const int preset = voicePresetSelector.getSelectedItemIndex();
        if (preset <= 0) return;
        struct VoicePreset { int mode; float tune, shape, rate, depth, mix, output; };
        static constexpr VoicePreset presets[] {
            { 0, 120.0f, 0.08f, 0.16f, 0.18f, 0.68f, 1.0f },
            { 1, 220.0f, 0.72f, 2.8f, 0.68f, 0.82f, 0.78f },
            { 2, 220.0f, 0.94f, 0.55f, 0.52f, 0.74f, 1.0f },
            { 3, 145.0f, 0.48f, 3.6f, 0.88f, 0.92f, 0.92f }
        };
        const auto& presetData = presets[juce::jlimit (0, 3, preset - 1)];
        auto setParameter = [this] (const char* id, float rawValue)
        {
            if (auto* parameter = audioProcessor.parameters.getParameter (id))
            {
                parameter->beginChangeGesture();
                parameter->setValueNotifyingHost (parameter->convertTo0to1 (rawValue));
                parameter->endChangeGesture();
            }
        };
        setParameter ("synthMode", static_cast<float> (presetData.mode));
        setParameter ("synthTune", presetData.tune);
        setParameter ("synthShape", presetData.shape);
        setParameter ("synthRate", presetData.rate);
        setParameter ("synthDepth", presetData.depth);
        setParameter ("synthMix", presetData.mix);
        setParameter ("synthOutputGain", presetData.output);
        voiceModeSelector.setSelectedItemIndex (presetData.mode, juce::dontSendNotification);
        if (voiceModeSelector.onChange) voiceModeSelector.onChange();
        voicePresetSelector.setSelectedId (preset + 1, juce::dontSendNotification);
        refreshKnobArtworkForBypass ("voiceBypass");
    };

    voiceModeSelector.addItemList (juce::StringArray { "SUB VOICE", "RING MOD", "VOWEL FORMANT", "LO-FI STUTTER" }, 1);
    voiceModeSelector.setJustificationType (juce::Justification::centred);
    voiceModeSelector.setTooltip ("Select a synth or vocal transformation. The five main knobs change roles with the selected engine.");
    addAndMakeVisible (voiceModeSelector);
    voiceModeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
        (audioProcessor.parameters, "synthMode", voiceModeSelector);
    voiceModeSelector.onChange = [this]
    {
        const int mode = juce::jlimit (0, 3, voiceModeSelector.getSelectedItemIndex());
        displayedVoiceMode = mode;
        if (voicePresetSelector.getSelectedId() != 1)
            voicePresetSelector.setSelectedId (1, juce::dontSendNotification);
        const std::array<std::array<juce::String, 5>, 4> names {{
            {{ "SUB ROOT", "WAVEFORM", "VIB RATE", "VIB DEPTH", "MIX" }},
            {{ "CARRIER", "WAVEFORM", "RING RATE", "SIDE BAND", "MIX" }},
            {{ "FORMANT SHIFT", "VOWEL", "SWEEP RATE", "SWEEP DEPTH", "MIX" }},
            {{ "SAMPLE RATE", "BIT DEPTH", "STUTTER RATE", "GATE DEPTH", "MIX" }}
        }};
        for (int i = 0; i < 5; ++i)
        {
            const int control = 15 + i;
            labels[static_cast<size_t> (control)]->setText (names[static_cast<size_t> (mode)][static_cast<size_t> (i)], juce::dontSendNotification);
            sliders[static_cast<size_t> (control)]->textFromValueFunction = [mode, i] (double value) -> juce::String
            {
                const float v = static_cast<float> (value);
                if (i == 0)
                {
                    const float n = juce::jlimit (0.0f, 1.0f, (v - 40.0f) / 400.0f);
                    if (mode == 0) return juce::String (juce::jmap (n, 30.0f, 120.0f), 1) + " Hz";
                    if (mode == 1) return juce::String (20.0f * std::pow (100.0f, n), 1) + " Hz";
                    if (mode == 2) return juce::String (juce::jmap (n, 0.70f, 1.45f), 2) + " x";
                    return juce::String (300.0f * std::pow (73.5f, n), 0) + " Hz";
                }
                if (i == 1)
                {
                    if (mode == 2)
                    {
                        const juce::StringArray vowels { "A", "E", "I", "O", "U" };
                        return vowels[juce::jlimit (0, 4, juce::roundToInt (v * 4.0f))];
                    }
                    if (mode == 3) return juce::String (juce::roundToInt (juce::jmap (v, 3.0f, 12.0f))) + " bit";
                    return v < 0.5f ? "SINE" : "SAW";
                }
                if (i == 2)
                {
                    const float n = juce::jlimit (0.0f, 1.0f, (v - 0.1f) / 7.9f);
                    const float hz = mode == 0 ? juce::jmap (n, 0.03f, 4.0f)
                        : (mode == 1 ? juce::jmap (n, 0.1f, 20.0f)
                        : (mode == 2 ? juce::jmap (n, 0.05f, 8.0f) : juce::jmap (n, 1.0f, 16.0f)));
                    return juce::String (hz, 2) + " Hz";
                }
                if (i == 3)
                {
                    const float amount = mode == 0 ? v * 12.0f : (mode == 1 ? v * 48.0f : (mode == 2 ? v * 2.0f : v * 100.0f));
                    return juce::String (amount, mode == 3 ? 0 : 1) + (mode == 3 ? "%" : (mode == 2 ? " vowel" : " st"));
                }
                return juce::String (v * 100.0f, 0) + "%";
            };
            sliders[static_cast<size_t> (control)]->valueFromTextFunction = [mode, i] (const juce::String& text) -> double
            {
                const auto upper = text.trim().toUpperCase();
                const float number = upper.retainCharacters ("0123456789.-").getFloatValue();
                if (i == 0)
                {
                    const float n = mode == 0 ? (number - 30.0f) / 90.0f
                        : (mode == 1 ? std::log (juce::jmax (20.0f, number) / 20.0f) / std::log (100.0f)
                        : (mode == 2 ? (number - 0.70f) / 0.75f
                                     : std::log (juce::jmax (300.0f, number) / 300.0f) / std::log (73.5f)));
                    return 40.0f + juce::jlimit (0.0f, 1.0f, n) * 400.0f;
                }
                if (i == 1)
                {
                    if (mode == 2)
                    {
                        if (upper == "E") return 0.25;
                        if (upper == "I") return 0.50;
                        if (upper == "O") return 0.75;
                        if (upper == "U") return 1.0;
                        if (upper == "A") return 0.0;
                    }
                    if (mode == 3) return juce::jlimit (3.0f, 12.0f, number) / 9.0f - 1.0f / 3.0f;
                    if (upper.contains ("SAW")) return 1.0;
                    if (upper.contains ("SINE")) return 0.0;
                    return juce::jlimit (0.0f, 1.0f, number);
                }
                if (i == 2)
                {
                    const float n = mode == 0 ? (number - 0.03f) / 3.97f
                        : (mode == 1 ? (number - 0.1f) / 19.9f
                        : (mode == 2 ? (number - 0.05f) / 7.95f : (number - 1.0f) / 15.0f));
                    return 0.1f + juce::jlimit (0.0f, 1.0f, n) * 7.9f;
                }
                if (i == 3)
                    return juce::jlimit (0.0f, 1.0f, number / (mode == 0 ? 12.0f : (mode == 1 ? 48.0f : (mode == 2 ? 2.0f : 100.0f))));
                return juce::jlimit (0.0f, 1.0f, number / 100.0f);
            };
            sliders[static_cast<size_t> (control)]->updateText();
            sliders[static_cast<size_t> (control)]->repaint();
        }
    };
    voiceModeSelector.onChange();
    voiceOutputLabel.setText ("OUTPUT LEVEL", juce::dontSendNotification);
    voiceOutputLabel.setJustificationType (juce::Justification::centred);
    voiceOutputLabel.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    voiceOutputLabel.setColour (juce::Label::textColourId, muted);
    addAndMakeVisible (voiceOutputLabel);
    voiceOutputSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    voiceOutputSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 68, 20);
    voiceOutputSlider.setColour (juce::Slider::textBoxTextColourId, bright);
    voiceOutputSlider.setNumDecimalPlacesToDisplay (1);
    voiceOutputSlider.textFromValueFunction = [] (double value)
    {
        return value <= 0.001 ? juce::String ("-INF dB")
                              : juce::String (juce::Decibels::gainToDecibels (static_cast<float> (value)), 1) + " dB";
    };
    voiceOutputSlider.valueFromTextFunction = [] (const juce::String& text) -> double
    {
        const auto upper = text.trim().toUpperCase();
        if (upper.contains ("INF")) return 0.0;
        const float decibels = upper.retainCharacters ("0123456789.-").getFloatValue();
        return juce::Decibels::decibelsToGain (decibels);
    };
    addAndMakeVisible (voiceOutputSlider);
    voiceOutputAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>
        (audioProcessor.parameters, "synthOutputGain", voiceOutputSlider);
    for (int i = 15; i <= 19; ++i)
        sliders[static_cast<size_t> (i)]->onValueChange = [this]
        {
            if (voicePresetSelector.getSelectedId() != 1)
                voicePresetSelector.setSelectedId (1, juce::dontSendNotification);
        };
    voiceOutputSlider.onValueChange = [this]
    {
        if (voicePresetSelector.getSelectedId() != 1)
            voicePresetSelector.setSelectedId (1, juce::dontSendNotification);
    };
    const std::array<juce::String, 3> voiceModeIDs { "bassMode", "combMode", "spaceTailMode" };
    const std::array<juce::StringArray, 3> voiceModeItems {
        juce::StringArray { "BASS VI OFF", "OCTAVE DOWN" },
        juce::StringArray { "RESONATOR OFF", "ROOT", "FIFTH", "OCTAVE", "MANUAL" },
        juce::StringArray { "STANDARD TAIL", "GATED TAIL", "REVERSE BLOOM" }
    };
    for (int i = 0; i < 3; ++i)
    {
        voiceTextureModeSelectors[static_cast<size_t> (i)] = std::make_unique<juce::ComboBox>();
        auto& selector = *voiceTextureModeSelectors[static_cast<size_t> (i)];
        selector.addItemList (voiceModeItems[static_cast<size_t> (i)], 1);
        selector.setJustificationType (juce::Justification::centred);
        selector.setTooltip ("Quick access to the matching voice texture mode. The Settings page selector stays in place too.");
        addAndMakeVisible (selector);
        voiceTextureModeAttachments[static_cast<size_t> (i)] =
            std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
                (audioProcessor.parameters, voiceModeIDs[static_cast<size_t> (i)], selector);
    }
    voiceBypassButton.onClick = [this]
    {
        const bool enableEngine = voiceBypassButton.getToggleState();
        if (auto* parameter = audioProcessor.parameters.getParameter ("voiceBypass"))
            parameter->setValueNotifyingHost (enableEngine ? 0.0f : 1.0f);
        voiceBypassButton.setButtonText (enableEngine ? "VOICE ON" : "VOICE OFF");
        refreshKnobArtworkForBypass ("voiceBypass");
    };
    const bool voiceEngineEnabled = audioProcessor.parameters.getRawParameterValue ("voiceBypass")->load() < 0.5f;
    voiceBypassButton.setToggleState (voiceEngineEnabled, juce::dontSendNotification);
    voiceBypassButton.setButtonText (voiceEngineEnabled ? "VOICE ON" : "VOICE OFF");
#else
    voiceBypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>
        (audioProcessor.parameters, "voiceBypass", voiceBypassButton);
    voiceBypassButton.onClick = [this]
    {
        voiceBypassButton.setButtonText (voiceBypassButton.getToggleState() ? "VOICE OFF" : "VOICE ON");
        refreshKnobArtworkForBypass ("voiceBypass");
    };
    voiceBypassButton.setButtonText (voiceBypassButton.getToggleState() ? "VOICE OFF" : "VOICE ON");
#endif

    // Dedicated Heavy page controls. Their bypass parameters are true in the
    // processor layout, so none of these stages affects audio until enabled.
    const std::array<const char*, 11> heavyIDs {
        "heavyAmpDrive", "heavyAmpTone", "heavyFuzzDrive", "heavyFuzzBlend",
        "heavyGateThreshold", "heavyCabinetTone", "heavyDoomWeight", "heavyDoomDensity", "heavyMix",
        "heavyFuzzTone", "heavyFuzzTightness"
    };
    const std::array<const char*, 11> heavyNames {
        "AMP DRIVE", "AMP TONE", "FUZZ DRIVE", "FUZZ BLEND",
        "GATE", "CAB TONE", "LOW WEIGHT", "DENSITY", "HEAVY BLEND", "FUZZ TONE", "FUZZ TIGHTNESS"
    };
    for (int i = 0; i < 11; ++i)
    {
        heavySliders[(size_t) i] = std::make_unique<juce::Slider>();
        auto& slider = *heavySliders[(size_t) i];
        slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        // Heavy Blend uses a narrower readout so its smaller control remains fully contained.
        slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, i == 8 ? 48 : 72, i == 8 ? 18 : 20);
        slider.setColour (juce::Slider::textBoxTextColourId, bright);
        slider.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colours::transparentBlack);
        // Restore the fine hardware-style outline around each numeric readout.
        slider.setColour (juce::Slider::textBoxOutlineColourId, panelEdge);
        slider.setColour (juce::Slider::textBoxHighlightColourId, violet);
        addAndMakeVisible (slider);
        heavyLabels[(size_t) i] = std::make_unique<juce::Label>();
        auto& label = *heavyLabels[(size_t) i];
        label.setText (heavyNames[(size_t) i], juce::dontSendNotification);
        label.setJustificationType (juce::Justification::centred);
        label.setFont (juce::Font (juce::FontOptions (10.0f, juce::Font::bold)));
        label.setColour (juce::Label::textColourId, muted);
        addAndMakeVisible (label);
        heavyAttachments[(size_t) i] =
            std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>
                (audioProcessor.parameters, heavyIDs[(size_t) i], slider);
    }

    const std::array<const char*, 3> heavyBypassIDs {
        "heavyAmpBypass", "heavyFuzzBypass", "heavyCabinetBypass"
    };
    const std::array<const char*, 3> heavyBypassNames { "AMP BYPASSED", "FUZZ BYPASSED", "CAB BYPASSED" };
    for (int i = 0; i < 3; ++i)
    {
        heavyBypassButtons[(size_t) i] = std::make_unique<juce::ToggleButton> (heavyBypassNames[(size_t) i]);
        auto& button = *heavyBypassButtons[(size_t) i];
        button.setClickingTogglesState (true);
        button.setColour (juce::ToggleButton::textColourId, bright);
        button.setColour (juce::ToggleButton::tickColourId, violet);
        button.setColour (juce::ToggleButton::tickDisabledColourId, panelEdge);
        addAndMakeVisible (button);
        heavyBypassAttachments[(size_t) i] =
            std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>
                (audioProcessor.parameters, heavyBypassIDs[(size_t) i], button);
        button.onClick = [this, i]
        {
            static const std::array<const char*, 3> offNames { "AMP BYPASSED", "FUZZ BYPASSED", "CAB BYPASSED" };
            static const std::array<const char*, 3> onNames { "AMP ACTIVE", "FUZZ ACTIVE", "CAB ACTIVE" };
            heavyBypassButtons[(size_t) i]->setButtonText (
                heavyBypassButtons[(size_t) i]->getToggleState() ? offNames[(size_t) i] : onNames[(size_t) i]);
        };
    }

    heavyMasterButton.setClickingTogglesState (true);
    heavyMasterButton.setColour (juce::ToggleButton::textColourId, bright);
    heavyMasterButton.setColour (juce::ToggleButton::tickColourId, violet);
    heavyMasterButton.setTooltip ("Enable or completely bypass the entire Heavy signal-processing section.");
    addAndMakeVisible (heavyMasterButton);
    heavyMasterAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>
        (audioProcessor.parameters, "heavyEnabled", heavyMasterButton);
    heavyMasterButton.onClick = [this]
    {
        heavyMasterButton.setButtonText (heavyMasterButton.getToggleState() ? "HEAVY ON" : "HEAVY OFF");
    };
    heavyMasterButton.setButtonText (heavyMasterButton.getToggleState() ? "HEAVY ON" : "HEAVY OFF");

    const std::array<const char*, 4> heavySelectorIDs {
        "heavyAmpCharacter", "heavyFuzzCharacter", "heavyRouting", "heavyFuzzModel"
    };
    const std::array<juce::StringArray, 4> heavySelectorItems {
        juce::StringArray { "British", "American", "Vintage", "Dark", "Blackstar Style", "Orange Style", "Modern High Gain" },
        juce::StringArray { "Thick", "Gated", "Octave" },
        juce::StringArray { "Amp Before Effects", "Amp After Effects" },
        juce::StringArray { "Classic", "Cloven Hoof Style", "Jupiter Style", "Eons Multi-Fuzz" }
    };
    for (int i = 0; i < 4; ++i)
    {
        heavySelectors[(size_t) i] = std::make_unique<juce::ComboBox>();
        heavySelectors[(size_t) i]->addItemList (heavySelectorItems[(size_t) i], 1);
        heavySelectors[(size_t) i]->setJustificationType (juce::Justification::centred);
        if (i == 3)
            heavySelectors[(size_t) i]->setTooltip ("Choose the Heavy fuzz voicing: Classic or pedal-inspired Cloven Hoof, Jupiter, and Eons-style textures.");
        addAndMakeVisible (*heavySelectors[(size_t) i]);
        heavySelectorAttachments[(size_t) i] =
            std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment>
                (audioProcessor.parameters, heavySelectorIDs[(size_t) i], *heavySelectors[(size_t) i]);
    }

    // Smaller initial footprint, with proportional resizing for desktop and laptop displays.
    setResizable (true, true);
    setResizeLimits (900, 650, 1600, 1125);
#if defined(__x86_64__) && JUCE_MAC
    transposeSlider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
    transposeSlider.getProperties().set ("knobScale", 0.58f);
    transposeSlider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 52, 17);
    transposeSlider.setNumDecimalPlacesToDisplay (0);
    transposeSlider.setTooltip ("True guitar pitch transpose from -12 to +12 semitones. Zero leaves the signal unchanged.");
    addAndMakeVisible (transposeSlider);
    transposeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>
        (audioProcessor.parameters, "transposeSemitones", transposeSlider);
    transposeLabel.setText ("", juce::dontSendNotification);
    transposeLabel.setVisible (false);
#endif
    modulationGlobalBypassButton.setClickingTogglesState (true);
    modulationGlobalBypassButton.setTooltip ("Master bypass for all six modulation modules. Starts bypassed.");
    modulationGlobalBypassButton.setColour (juce::ToggleButton::textColourId, bright);
    modulationGlobalBypassButton.setColour (juce::ToggleButton::tickColourId, violet);
    modulationGlobalBypassButton.setColour (juce::ToggleButton::tickDisabledColourId, panelEdge);
    addAndMakeVisible (modulationGlobalBypassButton);
    modulationGlobalBypassAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>
        (audioProcessor.parameters, "modulationGlobalBypass", modulationGlobalBypassButton);
    modulationGlobalBypassButton.onClick = [this]
    {
        modulationGlobalBypassButton.setButtonText (modulationGlobalBypassButton.getToggleState() ? "VOICE OFF" : "VOICE ON");
    };
    modulationGlobalBypassButton.setButtonText (modulationGlobalBypassButton.getToggleState() ? "VOICE OFF" : "VOICE ON");

    // New Modulation page: six independently bypassable processors with depth/rate controls.
    const std::array<juce::String, 6> moduleNames { "stereo", "analog", "rhythm", "filter", "organic", "drift" };
    const std::array<juce::String, 6> moduleTitles { "STEREO", "ANALOG", "RHYTHM", "FILTER", "ORGANIC", "DRIFT" };
    for (size_t i = 0; i < moduleNames.size(); ++i)
    {
        modulationModuleButtons[i].setButtonText (moduleTitles[i]);
        modulationModuleButtons[i].setClickingTogglesState (true);
        modulationModuleButtons[i].setTooltip (moduleTitles[i] + " modulation module enable/bypass.");
        addAndMakeVisible (modulationModuleButtons[i]);
        modulationModuleButtonAttachments[i] = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>
            (audioProcessor.parameters, moduleNames[i] + "Enabled", modulationModuleButtons[i]);
        const std::array<juce::String, 2> suffixes { "Amount", "Rate" };
        const std::array<juce::String, 2> captions { "DEPTH", "RATE" };
        for (size_t j = 0; j < 2; ++j)
        {
            modulationModuleSliders[i][j] = std::make_unique<juce::Slider>();
            auto& slider = *modulationModuleSliders[i][j];
            slider.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
            slider.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 58, 18);
            slider.setColour (juce::Slider::textBoxTextColourId, bright);
            addAndMakeVisible (slider);
            modulationModuleAttachments[i][j] = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>
                (audioProcessor.parameters, moduleNames[i] + suffixes[j], slider);
            modulationModuleLabels[i][j] = std::make_unique<juce::Label>();
            modulationModuleLabels[i][j]->setText (captions[j], juce::dontSendNotification);
            modulationModuleLabels[i][j]->setJustificationType (juce::Justification::centred);
            modulationModuleLabels[i][j]->setFont (juce::Font (juce::FontOptions (10.0f, juce::Font::bold)));
            modulationModuleLabels[i][j]->setColour (juce::Label::textColourId, muted);
            addAndMakeVisible (*modulationModuleLabels[i][j]);
        }
    }

    // Do not let JUCE lay out partially constructed child controls.
    // The editor can receive resize notifications while controls are being built.
    layoutReady = true;
    setSize (1067, 750);
    setPage (0);
}

void NOCTURNEFXAudioProcessorEditor::paint (juce::Graphics& g)
{

    const float actualW = static_cast<float> (getWidth());
    const float actualH = static_cast<float> (getHeight());
    g.fillAll (juce::Colour::fromRGB (5, 6, 11));
    g.addTransform (juce::AffineTransform::scale (actualW / 1280.0f, actualH / 900.0f));
    const float w = 1280.0f;
    const float h = 900.0f;

    juce::ColourGradient atmosphere (juce::Colour::fromRGB (49, 28, 69), 120.0f, 20.0f,
                                     juce::Colour::fromRGB (5, 7, 13), w, h, false);
    g.setGradientFill (atmosphere);
    g.fillAll();
    if (mainBackgroundImage.isValid())
        g.drawImageWithin (mainBackgroundImage, 0, 0, juce::roundToInt (w), juce::roundToInt (h),
                           juce::RectanglePlacement::fillDestination);
    // Darken the artwork slightly so labels and controls remain easy to read.
    g.setColour (juce::Colours::black.withAlpha (0.34f));
    g.fillRect (0.0f, 0.0f, w, h);
    if (backgroundArtwork != nullptr)
        backgroundArtwork->drawWithin (g, juce::Rectangle<float> (0, 0, w, h),
                                       juce::RectanglePlacement::stretchToFit, 0.20f);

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

    // Minimal brand-led masthead: no enclosing fascia or top control box.
    if (crescentLogoImage.isValid())
        g.drawImageWithin (crescentLogoImage, -14, -28, 150, 142,
                           juce::RectanglePlacement::centred);
    if (nocturneWordmarkImage.isValid())
        g.drawImageWithin (nocturneWordmarkImage, 230, 0, 820, 91,
                           juce::RectanglePlacement::centred);
    g.setColour (lavender.withAlpha (0.30f));
    g.drawLine (330.0f, 80.0f, 950.0f, 80.0f, 0.8f);

    if (currentPage == 3)
    {
        const juce::Rectangle<float> page (22.0f, 150.0f, w - 44.0f, 724.0f);
        g.setColour (juce::Colour::fromRGB (3, 5, 10));
        g.drawRoundedRectangle (page, 10.0f, 2.0f);
        if (panelTextureArtwork != nullptr)
            panelTextureArtwork->drawWithin (g, page.reduced (3.0f),
                                              juce::RectanglePlacement::stretchToFit, 0.16f);
        g.setColour (lavender.withAlpha (0.9f));
        g.fillRoundedRectangle (42.0f, 174.0f, 3.0f, 52.0f, 1.5f);
        g.setColour (bright);
        g.setFont (juce::Font (juce::FontOptions ("Copperplate", 24.0f, juce::Font::bold)));
        g.drawText ("SETTINGS", 58, 174, 520, 34, juce::Justification::left);
        g.setColour (muted);
        g.setFont (juce::Font (juce::FontOptions ("Arial", 10.0f, juce::Font::bold)));
        g.drawText ("INSTRUMENT VOICING  /  RESONANCE  /  CABINET  /  PRESET MANAGEMENT",
                    60, 211, 760, 16, juce::Justification::left);
        g.setColour (violet.withAlpha (0.22f));
        g.drawLine (42.0f, 242.0f, w - 42.0f, 242.0f, 1.0f);

        const std::array<juce::String, 6> settingNames {
#if defined(__x86_64__) && JUCE_MAC
            "PREAMP VOICE", "TUNER", "RESONATOR", "TRANSPOSE", "CABINET", "MODULATION LINK"
#else
            "PREAMP VOICE", "BASS VI", "RESONATOR", "SPACE TAIL", "CABINET", "MODULATION LINK"
#endif
        };
        for (int i = 0; i < 6; ++i)
        {
            const int col = i % 3;
            const int row = i / 3;
            const float x = 58.0f + (float) col * 397.0f;
            const float y = 278.0f + (float) row * 188.0f;
            juce::Rectangle<float> card (x, y, 350.0f, 142.0f);
            juce::ColourGradient cardShade (juce::Colour::fromRGB (29, 25, 43).withAlpha (0.20f), x, y,
                                            juce::Colour::fromRGB (7, 10, 19).withAlpha (0.34f),
                                            x + 350.0f, y + 142.0f, false);
            g.setGradientFill (cardShade);
            g.fillRoundedRectangle (card, 7.0f);
            g.setColour (lavender.withAlpha (0.45f));
            g.drawRoundedRectangle (card, 7.0f, 1.0f);
            g.setColour (bright);
            g.setFont (juce::Font (juce::FontOptions ("Copperplate", 12.0f, juce::Font::bold)));
            g.drawText (settingNames[(size_t) i], (int) x + 18, (int) y + 18, 300, 20,
                        juce::Justification::left);
            g.setColour (violet.withAlpha (0.18f));
            g.drawLine (x + 18.0f, y + 47.0f, x + 332.0f, y + 47.0f, 0.8f);
        }
        g.setColour (bright);
        g.setFont (juce::Font (juce::FontOptions ("Copperplate", 11.0f, juce::Font::bold)));
        g.drawText ("MASTER OUTPUT", 490, 680, 210, 20, juce::Justification::left);
#if defined(__x86_64__) && JUCE_MAC
        if (tunerOpen)
        {
            const juce::Rectangle<float> tunerArea (330.0f, 330.0f, 620.0f, 300.0f);
            g.setColour (juce::Colour::fromRGB (5, 7, 14).withAlpha (0.97f));
            g.fillRoundedRectangle (tunerArea, 10.0f);
            g.setColour (violet);
            g.drawRoundedRectangle (tunerArea, 10.0f, 1.4f);
            const float hz = audioProcessor.tunerFrequencyHz.load (std::memory_order_relaxed);
            g.setColour (bright);
            g.setFont (juce::Font (juce::FontOptions ("Copperplate", 22.0f, juce::Font::bold)));
            g.drawText ("CHROMATIC GUITAR TUNER", tunerArea.withHeight (35.0f), juce::Justification::centred);
            if (hz > 0.0f)
            {
                const float midi = 69.0f + 12.0f * std::log2 (hz / 440.0f);
                const int noteNumber = juce::roundToInt (midi);
                const float cents = (midi - noteNumber) * 100.0f;
                const int noteIndex = (noteNumber % 12 + 12) % 12;
                static const std::array<const char*, 12> noteNames { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
                const float centre = tunerArea.getCentreX();
                const float needleY = tunerArea.getY() + 218.0f;
                const float needleX = centre + juce::jlimit (-50.0f, 50.0f, cents) * 5.0f;
                g.setFont (juce::Font (juce::FontOptions ("Copperplate", 58.0f, juce::Font::bold)));
                g.drawText (juce::String (noteNames[(size_t) noteIndex]) + juce::String (noteNumber / 12 - 1),
                            tunerArea.withY (tunerArea.getY() + 48.0f).withHeight (72.0f), juce::Justification::centred);
                g.setFont (juce::Font (juce::FontOptions (13.0f)));
                g.setColour (muted);
                g.drawText (juce::String (hz, 1) + " Hz    " + juce::String (cents, 1) + " cents",
                            tunerArea.withY (tunerArea.getY() + 128.0f).withHeight (22.0f), juce::Justification::centred);
                g.drawLine (centre - 250.0f, needleY, centre + 250.0f, needleY, 2.0f);
                for (int mark = -50; mark <= 50; mark += 10)
                {
                    const float tx = centre + mark * 5.0f;
                    g.setColour (mark == 0 ? juce::Colour::fromRGB (86, 210, 153) : muted);
                    g.drawLine (tx, needleY - 16.0f, tx, needleY + 8.0f, mark == 0 ? 3.0f : 1.0f);
                }
                g.setColour (bright);
                g.drawLine (needleX, needleY - 42.0f, needleX, needleY + 8.0f, 3.0f);
                g.setColour (std::abs (cents) <= 5.0f ? juce::Colour::fromRGB (86, 210, 153) : juce::Colour::fromRGB (218, 151, 104));
                g.setFont (juce::Font (juce::FontOptions ("Copperplate", 12.0f, juce::Font::bold)));
                g.drawText (std::abs (cents) <= 5.0f ? "IN TUNE" : (cents < 0.0f ? "TUNE UP" : "TUNE DOWN"),
                            tunerArea.withY (tunerArea.getY() + 260.0f).withHeight (20.0f), juce::Justification::centred);
            }
            else
            {
                g.setFont (juce::Font (juce::FontOptions ("Copperplate", 24.0f, juce::Font::bold)));
                g.drawText ("PLAY A NOTE", tunerArea.withY (tunerArea.getY() + 120.0f).withHeight (40.0f), juce::Justification::centred);
            }
        }
#endif
        return;
    }


    if (currentPage == 5)
    {
        const juce::Rectangle<float> page (22.0f, 150.0f, w - 44.0f, 724.0f);
        // The NAM profile page uses outline-only sections so the shared background
        // remains fully visible through every panel.
        g.setColour (lavender.withAlpha (0.72f));
        g.drawRoundedRectangle (page, 10.0f, 1.4f);
        g.fillRoundedRectangle (42.0f, 174.0f, 3.0f, 52.0f, 1.5f);
        g.setColour (bright);
        g.setFont (juce::Font (juce::FontOptions ("Copperplate", 24.0f, juce::Font::bold)));
        g.drawText ("NAM PROFILES", 58, 174, 520, 34, juce::Justification::left);
        g.setColour (muted);
        g.setFont (juce::Font (juce::FontOptions ("Arial", 10.0f, juce::Font::bold)));
        g.drawText ("NEURAL AMP MODELER  /  IMPORT YOUR OWN CAPTURES  /  MANAGE YOUR AMP PROFILE",
                    60, 211, 900, 16, juce::Justification::left);
        g.setColour (violet.withAlpha (0.22f));
        g.drawLine (42.0f, 242.0f, w - 42.0f, 242.0f, 1.0f);

        const std::array<juce::String, 3> titles {
            "NAM PROFILE", "CABINET IR", "PROFILE COMPATIBILITY"
        };
        const std::array<juce::String, 3> descriptions {
            "LOAD AND ACTIVATE A NAM CAPTURE",
            "LOAD A FACTORY OR YOUR OWN WAV IR",
            "IMPORT A .NAM FILE FROM YOUR COMPUTER"
        };
        const std::array<float, 3> xs { 58.0f, 455.0f, 852.0f };
        for (int i = 0; i < 3; ++i)
        {
            juce::Rectangle<float> card (xs[(size_t) i], 278.0f, 370.0f, 430.0f);
            g.setColour (lavender.withAlpha (0.42f));
            g.drawRoundedRectangle (card, 8.0f, 1.0f);
            g.setColour (bright);
            g.setFont (juce::Font (juce::FontOptions ("Copperplate", 15.0f, juce::Font::bold)));
            g.drawText (titles[(size_t) i], (int) xs[(size_t) i] + 22, 302, 326, 24,
                        juce::Justification::left);
            g.setColour (muted);
            g.setFont (juce::Font (juce::FontOptions ("Arial", 8.5f, juce::Font::bold)));
            g.drawText (descriptions[(size_t) i], (int) xs[(size_t) i] + 22, 332, 326, 28,
                        juce::Justification::left);
            g.setColour (violet.withAlpha (0.20f));
            g.drawLine (xs[(size_t) i] + 20.0f, 372.0f, xs[(size_t) i] + 350.0f, 372.0f, 0.8f);
        }

        g.setColour (bright);
        g.setFont (juce::Font (juce::FontOptions ("Arial", 10.0f, juce::Font::bold)));
        g.drawText ("Choose a factory IR or import your own WAV cabinet response.",
                    480, 620, 320, 24, juce::Justification::centredLeft);
        g.setColour (muted);
        g.setFont (juce::Font (juce::FontOptions ("Arial", 9.5f, juce::Font::plain)));
        g.drawFittedText ("Enable USER IR to use your imported impulse response. Factory choices are available in the dropdown.",
                          juce::Rectangle<int> (480, 648, 320, 44), juce::Justification::topLeft, 3);
        g.setColour (bright);
        g.setFont (juce::Font (juce::FontOptions ("Arial", 11.0f, juce::Font::bold)));
        g.drawText ("Choose a compatible .nam capture.",
                    878, 420, 320, 30, juce::Justification::centredLeft);
        g.setColour (muted);
        g.setFont (juce::Font (juce::FontOptions ("Arial", 10.0f, juce::Font::plain)));
        g.drawFittedText ("NOCTURNEFX copies imported captures into its application-data folder so the plugin can find them again.",
                          juce::Rectangle<int> (878, 462, 320, 100), juce::Justification::topLeft, 4);
        return;
    }

    if (currentPage == 4)
    {
        const juce::Rectangle<float> page (22.0f, 150.0f, w - 44.0f, 724.0f);
        // Keep the Heavy page transparent like the other pages so the shared
        // background artwork remains visible behind every control section.
        g.setColour (juce::Colour::fromRGB (3, 5, 10).withAlpha (0.0f));
        g.drawRoundedRectangle (page, 10.0f, 2.0f);
        g.setColour (lavender.withAlpha (0.9f));
        g.fillRoundedRectangle (42.0f, 174.0f, 3.0f, 52.0f, 1.5f);
        g.setColour (bright);
        g.setFont (juce::Font (juce::FontOptions ("Copperplate", 24.0f, juce::Font::bold)));
        g.drawText ("HEAVY", 58, 174, 430, 34, juce::Justification::left);
        g.setColour (muted);
        g.setFont (juce::Font (juce::FontOptions ("Arial", 10.0f, juce::Font::bold)));
        g.drawText ("HIGH-GAIN AMP  /  FUZZ  /  CABINET  /  DOOM WEIGHT",
                    60, 211, 760, 16, juce::Justification::left);
        g.setColour (violet.withAlpha (0.22f));
        g.drawLine (42.0f, 242.0f, w - 42.0f, 242.0f, 1.0f);

        const std::array<juce::String, 3> names { "AMP / POWER STAGE", "FUZZ ENGINE", "CABINET / DOOM CONTROL" };
        const std::array<juce::String, 3> details {
            "British / American / Vintage / Dark",
            "Thick / Gated / Octave-style",
            "Speaker roll-off / low-end weight / density"
        };
        for (int i = 0; i < 3; ++i)
        {
            const float x = 42.0f + (float) i * 405.0f;
            juce::Rectangle<float> card (x, 270.0f, 382.0f, 500.0f);
            juce::ColourGradient cardShade (juce::Colour::fromRGB (29, 25, 43).withAlpha (0.20f), x, 270.0f,
                                            juce::Colour::fromRGB (7, 10, 19).withAlpha (0.36f), x + 382.0f, 770.0f, false);
            g.setGradientFill (cardShade);
            g.fillRoundedRectangle (card, 8.0f);
            g.setColour (lavender.withAlpha (0.48f));
            g.drawRoundedRectangle (card, 8.0f, 1.0f);
            g.setColour (bright);
            g.setFont (juce::Font (juce::FontOptions ("Copperplate", 13.0f, juce::Font::bold)));
            g.drawText (names[(size_t) i], (int) x + 20, 292, 340, 22, juce::Justification::left);
            g.setColour (muted);
            g.setFont (juce::Font (juce::FontOptions ("Arial", 9.5f, juce::Font::plain)));
            g.drawText (details[(size_t) i], (int) x + 20, 318, 340, 18, juce::Justification::left);
            g.setColour (violet.withAlpha (0.18f));
            g.drawLine (x + 18.0f, 348.0f, x + 364.0f, 348.0f, 0.8f);
        }
        g.setColour (muted);
        g.setFont (juce::Font (juce::FontOptions ("Arial", 9.0f, juce::Font::plain)));
        g.drawFittedText ("2x oversampling is applied only while the nonlinear amp or fuzz stages are active. Cabinet shaping uses efficient filtering, not convolution.",
                          juce::Rectangle<int> (64, 790, 1152, 34), juce::Justification::centred, 2);
        return;
    }

    if (currentPage == 1)
    {
        juce::Rectangle<float> voicePage (22.0f, 150.0f, w - 44.0f, 724.0f);
        // Keep the Voice page completely transparent; only its outline frames the controls.
        juce::ColourGradient voiceMetal (juce::Colour::fromRGB (58, 43, 76).withAlpha (0.0f), 22.0f, 150.0f,
                                         juce::Colour::fromRGB (8, 13, 23).withAlpha (0.0f), w - 22.0f, 874.0f, false);
        g.setGradientFill (voiceMetal);
        g.setColour (juce::Colour::fromRGB (3, 5, 10));
        g.drawRoundedRectangle (voicePage, 10.0f, 2.0f);
        if (voiceTextureArtwork != nullptr)
            voiceTextureArtwork->drawWithin (g, voicePage.reduced (3.0f),
                                              juce::RectanglePlacement::stretchToFit, 0.0f);
        g.setColour (lavender.withAlpha (0.85f));
        g.fillRoundedRectangle (42.0f, 174.0f, 3.0f, 52.0f, 1.5f);
        g.setColour (bright);
        g.setFont (juce::Font (juce::FontOptions ("Copperplate", 24.0f, juce::Font::bold)));
#if defined(__x86_64__) && JUCE_MAC
        g.drawText ("MODULATION MATRIX", 58, 174, 430, 34, juce::Justification::left);
#else
        g.drawText ("MODULATION MATRIX", 58, 174, 430, 34, juce::Justification::left);
#endif
        g.setColour (muted);
        g.setFont (juce::Font (juce::FontOptions ("Arial", 10.0f, juce::Font::bold)));
#if defined(__x86_64__) && JUCE_MAC
        g.drawText ("STEREO MOVEMENT  /  ANALOG INSTABILITY  /  RHYTHMIC MOTION  /  FILTER SWEEPS",
                    60, 211, 850, 16, juce::Justification::left);
#else
        g.drawText ("STEREO MOVEMENT  /  ANALOG INSTABILITY  /  RHYTHMIC MOTION  /  FILTER SWEEPS",
                    60, 211, 850, 16, juce::Justification::left);
#endif
        g.setColour (violet.withAlpha (0.22f));
        g.drawLine (42.0f, 242.0f, w - 42.0f, 242.0f, 1.0f);
        // Framed, hardware-style oscilloscope inspired by the supplied reference.
        const juce::Rectangle<float> housing (38.0f, 250.0f, w - 76.0f, 244.0f);
        juce::ColourGradient frameMetal (juce::Colour::fromRGB (125, 126, 139), housing.getX(), housing.getY(),
                                         juce::Colour::fromRGB (24, 26, 36), housing.getRight(), housing.getBottom(), false);
        g.setColour (juce::Colours::black.withAlpha (0.95f));
        g.fillRoundedRectangle (housing.translated (0.0f, 5.0f), 12.0f);
        g.setGradientFill (frameMetal);
        g.fillRoundedRectangle (housing, 12.0f);
        g.setColour (juce::Colour::fromRGB (7, 9, 16));
        g.drawRoundedRectangle (housing, 12.0f, 3.0f);
        g.setColour (juce::Colour::fromRGB (190, 184, 205).withAlpha (0.28f));
        g.drawRoundedRectangle (housing.reduced (4.0f), 9.0f, 1.0f);
        auto bezel = housing.reduced (18.0f, 15.0f);
        juce::ColourGradient bezelMetal (juce::Colour::fromRGB (7, 8, 15), bezel.getX(), bezel.getY(),
                                         juce::Colour::fromRGB (36, 36, 49), bezel.getRight(), bezel.getBottom(), false);
        g.setGradientFill (bezelMetal);
        g.fillRoundedRectangle (bezel, 9.0f);
        g.setColour (juce::Colour::fromRGB (3, 4, 10));
        g.drawRoundedRectangle (bezel, 9.0f, 2.0f);

        const juce::Rectangle<float> display (bezel.getX() + 12.0f, bezel.getY() + 10.0f,
                                               bezel.getWidth() - 24.0f, bezel.getHeight() - 20.0f);
        juce::ColourGradient screen (juce::Colour::fromRGB (17, 8, 30), display.getX(), display.getY(),
                                     juce::Colour::fromRGB (3, 5, 13), display.getRight(), display.getBottom(), false);
        g.setGradientFill (screen);
        g.fillRoundedRectangle (display, 5.0f);
        g.setColour (violet.withAlpha (0.8f));
        g.drawRoundedRectangle (display, 5.0f, 1.2f);

        const float waveLeft = display.getX() + 8.0f;
        const float waveWidth = display.getWidth() - 16.0f;
        const float waveCentre = display.getCentreY() + 2.0f;
        const float waveHeight = display.getHeight() * 0.34f;
        const float top = display.getY() + 8.0f;
        const float bottom = display.getBottom() - 8.0f;
        juce::Path clip;
        clip.addRoundedRectangle (display.reduced (1.0f), 4.0f);
        g.saveState();
        g.reduceClipRegion (clip);

        // Fine oscilloscope graticule and central time/voltage axes.
        for (int i = 0; i <= 12; ++i)
        {
            const float x = waveLeft + waveWidth * (float) i / 12.0f;
            g.setColour (lavender.withAlpha (i == 6 ? 0.28f : 0.10f));
            g.drawVerticalLine (juce::roundToInt (x), top, bottom);
        }
        for (int i = 0; i <= 6; ++i)
        {
            const float y = top + (bottom - top) * (float) i / 6.0f;
            g.setColour (lavender.withAlpha (i == 3 ? 0.32f : 0.10f));
            g.drawHorizontalLine (juce::roundToInt (y), waveLeft, waveLeft + waveWidth);
        }
        g.setColour (lavender.withAlpha (0.25f));
        for (int tick = 0; tick <= 60; ++tick)
        {
            const float x = waveLeft + waveWidth * (float) tick / 60.0f;
            g.drawLine (x, waveCentre - (tick % 5 == 0 ? 5.0f : 2.0f),
                        x, waveCentre + (tick % 5 == 0 ? 5.0f : 2.0f), 0.7f);
        }

        // Compare the incoming dry signal with the actual modulation output.
        juce::Path mainWave, smoothWave, detailWave;
        float energy = 0.0f;
        for (int i = 0; i < 64; ++i)
        {
            const float dry = juce::jlimit (-1.0f, 1.0f, displayedVoiceWaveform[(size_t) i]);
#if defined(__x86_64__) && JUCE_MAC
            const float processed = juce::jlimit (-1.0f, 1.0f, displayedProcessedVoiceWaveform[(size_t) i]);
            const float difference = juce::jlimit (-1.0f, 1.0f, processed - dry);
            energy += std::abs (dry);
            const float x = waveLeft + waveWidth * (float) i / 63.0f;
            const float yMain = waveCentre - dry * waveHeight;
            const float ySmooth = waveCentre - processed * waveHeight;
            const float yDetail = waveCentre - difference * waveHeight * 0.70f;
#else
            const float prev = displayedVoiceWaveform[(size_t) juce::jmax (0, i - 1)];
            const float next = displayedVoiceWaveform[(size_t) juce::jmin (63, i + 1)];
            const float smooth = (prev + dry * 2.0f + next) * 0.25f;
            const float detail = dry - smooth;
            energy += std::abs (dry);
            const float x = waveLeft + waveWidth * (float) i / 63.0f;
            const float yMain = waveCentre - dry * waveHeight;
            const float ySmooth = waveCentre - smooth * waveHeight * 0.78f;
            const float yDetail = waveCentre - (smooth + detail * 2.2f) * waveHeight * 0.66f;
#endif
            if (i == 0)
            {
                mainWave.startNewSubPath (x, yMain);
                smoothWave.startNewSubPath (x, ySmooth);
                detailWave.startNewSubPath (x, yDetail);
            }
            else
            {
                mainWave.lineTo (x, yMain);
                smoothWave.lineTo (x, ySmooth);
                detailWave.lineTo (x, yDetail);
            }
        }
        energy /= 64.0f;
        const float glowAlpha = 0.35f + juce::jmin (0.55f, energy * 1.8f);
        g.setColour (juce::Colour::fromRGB (177, 67, 255).withAlpha (0.22f + energy * 0.45f));
        g.strokePath (mainWave, juce::PathStrokeType (13.0f));
        g.setColour (juce::Colour::fromRGB (194, 105, 255).withAlpha (0.30f));
        g.strokePath (mainWave, juce::PathStrokeType (7.0f));
        g.setColour (juce::Colour::fromRGB (245, 207, 255).withAlpha (glowAlpha));
        g.strokePath (mainWave, juce::PathStrokeType (2.7f));
#if defined(__x86_64__) && JUCE_MAC
        g.setColour (juce::Colour::fromRGB (111, 214, 198).withAlpha (0.88f));
#else
        g.setColour (juce::Colour::fromRGB (218, 133, 255).withAlpha (0.78f));
#endif
        g.strokePath (smoothWave, juce::PathStrokeType (1.4f));
#if defined(__x86_64__) && JUCE_MAC
        g.setColour (juce::Colour::fromRGB (180, 92, 255).withAlpha (0.58f));
        g.strokePath (detailWave, juce::PathStrokeType (0.9f));
        g.setFont (juce::Font (juce::FontOptions (8.0f, juce::Font::bold)));
        g.setColour (juce::Colour::fromRGB (245, 207, 255).withAlpha (0.9f));
        g.drawText ("DRY", juce::Rectangle<int> (juce::roundToInt (display.getRight() - 102.0f),
                                                    juce::roundToInt (display.getY() + 7.0f), 34, 12),
                    juce::Justification::right);
        g.setColour (juce::Colour::fromRGB (111, 214, 198).withAlpha (0.95f));
        g.drawText ("VOICE OUT", juce::Rectangle<int> (juce::roundToInt (display.getRight() - 64.0f),
                                                          juce::roundToInt (display.getY() + 7.0f), 56, 12),
                    juce::Justification::right);
#else
        g.setColour (juce::Colour::fromRGB (180, 92, 255).withAlpha (0.72f));
        g.strokePath (detailWave, juce::PathStrokeType (1.0f));
#endif

        // A narrow luminous sweep and tiny hardware indicator lamps.
        const float scanX = waveLeft + (float) (visualizerFrame % 192) / 192.0f * waveWidth;
        g.setColour (lavender.withAlpha (0.08f));
        g.fillRect (scanX - 8.0f, top, 16.0f, bottom - top);
        g.setColour (lavender.withAlpha (0.52f));
        g.drawVerticalLine (juce::roundToInt (scanX), top, bottom);
        g.restoreState();

        auto drawBolt = [&g] (float x, float y)
        {
            g.setColour (juce::Colour::fromRGB (8, 9, 14));
            g.fillEllipse (x - 3.4f, y - 3.4f, 6.8f, 6.8f);
            g.setColour (juce::Colour::fromRGB (175, 174, 190).withAlpha (0.75f));
            g.drawEllipse (x - 2.3f, y - 2.3f, 4.6f, 4.6f, 0.8f);
            g.drawLine (x - 1.2f, y + 1.0f, x + 1.2f, y - 1.0f, 0.7f);
        };
        drawBolt (housing.getX() + 11.0f, housing.getY() + 12.0f);
        drawBolt (housing.getRight() - 11.0f, housing.getY() + 12.0f);
        drawBolt (housing.getX() + 11.0f, housing.getBottom() - 12.0f);
        drawBolt (housing.getRight() - 11.0f, housing.getBottom() - 12.0f);
        g.setColour (lavender.withAlpha (0.22f));
        g.fillEllipse (housing.getX() + 9.0f, housing.getCentreY() - 5.0f, 10.0f, 10.0f);
        g.setColour (juce::Colour::fromRGB (205, 115, 255).withAlpha (0.95f));
        g.fillEllipse (housing.getX() + 12.0f, housing.getCentreY() - 2.0f, 4.0f, 4.0f);
        for (const auto& controlBay : { juce::Rectangle<float> (38.0f, 500.0f, w - 76.0f, 174.0f),
                                        juce::Rectangle<float> (38.0f, 686.0f, w - 76.0f, 174.0f) })
        {
            juce::ColourGradient controlShade (juce::Colour::fromRGB (29, 25, 43).withAlpha (0.17f),
                                                controlBay.getX(), controlBay.getY(),
                                                juce::Colour::fromRGB (7, 10, 19).withAlpha (0.30f),
                                                controlBay.getRight(), controlBay.getBottom(), false);
            g.setGradientFill (controlShade);
            g.fillRoundedRectangle (controlBay, 7.0f);
            g.setColour (lavender.withAlpha (0.24f));
            g.drawRoundedRectangle (controlBay, 7.0f, 0.8f);
        }
        g.setColour (muted);
        g.setFont (juce::Font (juce::FontOptions ("Arial", 8.0f, juce::Font::bold)));
#if defined(__x86_64__) && JUCE_MAC
        g.drawText ("VOICE LAB  /  DRY INPUT + PROCESSED", 52, 264, 340, 12, juce::Justification::left);
#else
        g.drawText ("LIVE INPUT  /  OSCILLOSCOPE", 52, 264, 250, 12, juce::Justification::left);
#endif
#if defined(__x86_64__) && JUCE_MAC
        g.drawText ("VOICE ENGINE CONTROLS", 48, 515, 300, 14, juce::Justification::left);
        g.drawText ("SOURCE TEXTURE / RESONATOR", 48, 690, 360, 14, juce::Justification::left);
#else
        g.drawText ("SYNTHESIS PARAMETERS", 48, 515, 300, 14, juce::Justification::left);
        g.drawText ("PERFORMANCE / TEXTURE", 48, 690, 300, 14, juce::Justification::left);
#endif
        g.setColour (violet.withAlpha (0.24f));
        g.drawLine (48.0f, 682.0f, w - 48.0f, 682.0f, 1.0f);
        return;
    }

    if (currentPage == 2)
    {
        const juce::Rectangle<float> page (22.0f, 150.0f, w - 44.0f, 724.0f);
        juce::ColourGradient metal (juce::Colour::fromRGB (55, 39, 75).withAlpha (0.0f), 22.0f, 150.0f,
                                    juce::Colour::fromRGB (8, 13, 23).withAlpha (0.0f), w - 22.0f, 874.0f, false);
        g.setGradientFill (metal);
        g.setColour (juce::Colour::fromRGB (3, 5, 10));
        g.drawRoundedRectangle (page, 10.0f, 2.0f);
        if (panelTextureArtwork != nullptr)
            panelTextureArtwork->drawWithin (g, page.reduced (3.0f),
                                              juce::RectanglePlacement::stretchToFit, 0.18f);
        g.setColour (lavender.withAlpha (0.9f));
        g.fillRoundedRectangle (42.0f, 174.0f, 3.0f, 52.0f, 1.5f);
        g.setColour (bright);
        g.setFont (juce::Font (juce::FontOptions ("Copperplate", 24.0f, juce::Font::bold)));
        g.drawText ("TONE", 58, 174, 520, 34, juce::Justification::left);
        g.setColour (muted);
        g.setFont (juce::Font (juce::FontOptions ("Arial", 10.0f, juce::Font::bold)));
        g.drawText ("AMPLITUDE MOVEMENT  /  FREQUENCY SHAPING  /  SATURATION",
                    60, 211, 700, 16, juce::Justification::left);
        g.setColour (violet.withAlpha (0.22f));
        g.drawLine (42.0f, 242.0f, w - 42.0f, 242.0f, 1.0f);

        const std::array<juce::String, 3> titles { "TREMOLO", "3-BAND EQ", "PICK ATTACK" };
        const std::array<juce::String, 3> descriptions {
            "PULSE / AMPLITUDE MODULATION", "LOW / MID / HIGH TONE CONTROL", "TRANSIENT SHAPING / PICK PRESENCE"
        };
        const std::array<float, 3> xs { 48.0f, 464.0f, 880.0f };
        const std::array<juce::Colour, 3> colours {
            juce::Colour::fromRGB (176, 125, 255),
            juce::Colour::fromRGB (135, 154, 255),
            juce::Colour::fromRGB (214, 128, 239)
        };
        for (int i = 0; i < 3; ++i)
        {
            const float x = xs[(size_t) i];
            juce::Rectangle<float> card (x, 270.0f, 352.0f, 520.0f);
            juce::ColourGradient cardMetal (juce::Colour::fromRGB (29, 25, 43).withAlpha (0.19f), x, 270.0f,
                                            juce::Colour::fromRGB (7, 10, 19).withAlpha (0.34f), x + 352.0f, 790.0f, false);
            g.setGradientFill (cardMetal);
            g.fillRoundedRectangle (card, 8.0f);
            g.setColour (colours[(size_t) i].withAlpha (0.38f));
            g.drawRoundedRectangle (card, 8.0f, 1.0f);
            g.fillRoundedRectangle (x + 16.0f, 286.0f, 3.0f, 44.0f, 1.5f);
            g.setColour (colours[(size_t) i].withAlpha (0.13f));
            g.setFont (juce::Font (juce::FontOptions ("Arial", 50.0f, juce::Font::bold)));
            g.setColour (bright);
            g.setFont (juce::Font (juce::FontOptions ("Copperplate", 20.0f, juce::Font::bold)));
            g.drawText (titles[(size_t) i], (int) x + 24, 292, 290, 28, juce::Justification::left);
            g.setColour (muted);
            g.setFont (juce::Font (juce::FontOptions ("Arial", 8.5f, juce::Font::bold)));
            g.drawText (descriptions[(size_t) i], (int) x + 25, 322, 300, 16, juce::Justification::left);
            g.setColour (colours[(size_t) i].withAlpha (0.18f));
            g.drawLine (x + 22.0f, 420.0f, x + 330.0f, 420.0f, 1.0f);
        }
        g.setColour (muted.withAlpha (0.62f));
        g.setFont (juce::Font (juce::FontOptions ("Arial", 7.0f, juce::Font::bold)));
        g.drawText ("NOCTURNE FX  •  TONE SHAPING / MODULATION",
                    30, 882, 500, 10, juce::Justification::left);
        return;
    }

    // Five dedicated effect bays; the two-control Preamp is intentionally compact.
    const std::array<juce::String, 5> names { "DRIVE", "CHORUS", "FLANG", "TAPE ECHO", "SPACE" };
    const std::array<juce::String, 5> descriptors {
        "AMP DRIVE / TONE", "MODULATION / WIDTH", "JET / RESONANCE",
        "MAGNETIC LOOP / INSTABILITY", "AMBIENCE / DECAY"
    };
    const std::array<juce::String, 5> indices { "01", "02", "03", "04", "05" };
    const std::array<juce::Colour, 5> accents {
        juce::Colour::fromRGB (194, 129, 255),
        juce::Colour::fromRGB (143, 133, 255),
        juce::Colour::fromRGB (203, 111, 255),
        juce::Colour::fromRGB (211, 116, 220),
        juce::Colour::fromRGB (154, 157, 255)
    };
    const std::array<float, 5> bayX { 22.0f, 264.0f, 528.0f, 742.0f, 1006.0f };
    const std::array<float, 5> bayW { 230.0f, 252.0f, 202.0f, 252.0f, 252.0f };

    for (int i = 0; i < 5; ++i)
    {
        const float x = bayX[(size_t) i];
        const float y = 150.0f;
        const float pw = bayW[(size_t) i];
        const float ph = 700.0f;
        const auto accent = accents[(size_t) i];
        juce::Rectangle<float> bay (x, y, pw, ph);

        juce::ColourGradient body (juce::Colour::fromRGB (29, 25, 43).withAlpha (0.18f), x, y,
                                   juce::Colour::fromRGB (7, 10, 19).withAlpha (0.32f), x + pw, y + ph, false);
        g.setGradientFill (body);
        g.fillRoundedRectangle (bay, 8.0f);
        g.setColour (juce::Colour::fromRGB (3, 5, 10));
        g.drawRoundedRectangle (bay, 8.0f, 2.0f);
        g.setColour (silver.withAlpha (0.18f));
        g.drawRoundedRectangle (bay.reduced (2.0f), 6.0f, 0.8f);

        juce::ColourGradient rail (juce::Colour::fromRGB (74, 63, 91).withAlpha (0.0f), x + 8.0f, y + 8.0f,
                                   juce::Colour::fromRGB (21, 24, 36).withAlpha (0.0f), x + pw - 8.0f, y + 59.0f, false);
        g.setGradientFill (rail);
        // Header rail is transparent so the supplied background remains visible.
        g.setColour (accent.withAlpha (0.95f));
        g.fillRoundedRectangle (x + 12.0f, y + 16.0f, 2.5f, 37.0f, 1.0f);
        g.setColour (accent.withAlpha (0.22f));
        g.fillRoundedRectangle (x + 15.0f, y + 68.0f, 1.0f, ph - 88.0f, 0.5f);
        g.fillRoundedRectangle (x + pw - 16.0f, y + 68.0f, 1.0f, ph - 88.0f, 0.5f);

        const auto titleArea = juce::Rectangle<int> ((int) x + 24, (int) y + 20,
            i == 0 ? 130 : (i == 2 ? 82 : (int) pw - 48), 23);
        g.setFont (juce::Font (juce::FontOptions ("Copperplate", 17.0f, juce::Font::bold)));
        g.setColour (juce::Colours::black.withAlpha (0.58f));
        g.drawText (names[(size_t) i], titleArea.translated (1, 1), juce::Justification::left);
        g.setColour (bright);
        g.drawText (names[(size_t) i], titleArea, juce::Justification::left);
        const auto descriptorArea = juce::Rectangle<int> ((int) x + 25, (int) y + 43, (int) pw - 48, 14);
        g.setFont (juce::Font (juce::FontOptions ("Arial", 8.5f, juce::Font::bold)));
        g.setColour (juce::Colours::black.withAlpha (0.52f));
        g.drawText (descriptors[(size_t) i], descriptorArea.translated (1, 1), juce::Justification::left);
        g.setColour (juce::Colour::fromRGB (185, 179, 196));
        g.drawText (descriptors[(size_t) i], descriptorArea, juce::Justification::left);

        g.setColour (accent.withAlpha (0.0f));
        juce::Path trace;
        const float traceY = y + 105.0f;
        trace.startNewSubPath (x + 24.0f, traceY + 18.0f);
        for (int k = 0; k < 8; ++k)
        {
            const float px = x + 24.0f + static_cast<float> (k) * (pw - 48.0f) / 7.0f;
            const float py = traceY + 18.0f + std::sin (static_cast<float> (k) * 1.7f + i) * (7.0f + (i + 1) * 2.0f);
            trace.lineTo (px, py);
        }
        g.strokePath (trace, juce::PathStrokeType (1.1f));
        g.setColour (accent.withAlpha (0.0f));
        for (int k = 0; k < 6; ++k)
        {
            const float tx = x + 25.0f + k * (pw - 50.0f) / 5.0f;
            g.drawLine (tx, y + 136.0f, tx, y + 143.0f + (k % 3) * 3.0f, 0.8f);
        }

        // No panel fill or texture: controls sit directly over the main background.
        g.setColour (accent.withAlpha (0.13f));
        g.drawRoundedRectangle (x + 13.0f, y + 152.0f, pw - 26.0f, ph - 166.0f, 4.0f, 0.8f);
        g.setColour (juce::Colours::white.withAlpha (0.0f));
        for (int k = 0; k < 15; ++k)
            g.drawHorizontalLine ((int) (y + 160.0f + k * 31.0f), x + 18.0f, x + pw - 18.0f);
        drawScrew (x + 12.0f, y + 12.0f);
        drawScrew (x + pw - 12.0f, y + 12.0f);
        drawScrew (x + 12.0f, y + ph - 12.0f);
        drawScrew (x + pw - 12.0f, y + ph - 12.0f);
    }

    // Live stereo input/output meters are drawn last so the bay artwork cannot cover them.
    if (currentPage == 0)
    {
        auto drawMeter = [&g] (float x, float y, const juce::String& name,
                               const std::array<float, 2>& levels, juce::Colour accent)
        {
            g.setColour (juce::Colour::fromRGB (7, 8, 15).withAlpha (0.96f));
            g.fillRoundedRectangle (x, y, 168.0f, 43.0f, 5.0f);
            g.setColour (accent.withAlpha (0.95f));
            g.setFont (juce::Font (juce::FontOptions ("Arial", 8.0f, juce::Font::bold)));
            g.drawText (name, (int) x + 7, (int) y + 3, 40, 12, juce::Justification::left);
            for (int ch = 0; ch < 2; ++ch)
            {
                const float barY = y + 17.0f + ch * 10.0f;
                const float db = levels[(size_t) ch] > 0.00001f
                    ? juce::Decibels::gainToDecibels (levels[(size_t) ch], -48.0f) : -48.0f;
                const float amount = juce::jlimit (0.0f, 1.0f, (db + 48.0f) / 48.0f);
                g.setColour (juce::Colour::fromRGB (35, 34, 47));
                g.fillRoundedRectangle (x + 48.0f, barY, 111.0f, 5.0f, 2.0f);
                const float fillWidth = 111.0f * amount;
                g.setColour (accent.withAlpha (0.28f));
                g.fillRoundedRectangle (x + 48.0f, barY - 1.0f, fillWidth, 7.0f, 2.0f);
                g.setColour (accent);
                g.fillRoundedRectangle (x + 48.0f, barY, fillWidth, 5.0f, 2.0f);
            }
            g.setColour (muted.withAlpha (0.95f));
            g.setFont (juce::Font (juce::FontOptions (6.5f)));
            g.drawText ("L", (int) x + 39, (int) y + 15, 8, 8, juce::Justification::centred);
            g.drawText ("R", (int) x + 39, (int) y + 25, 8, 8, juce::Justification::centred);
        };
        drawMeter (454.0f, 826.0f, "INPUT", displayedInputLevel, juce::Colour::fromRGB (126, 202, 190));
        drawMeter (636.0f, 826.0f, "OUTPUT", displayedOutputLevel, juce::Colour::fromRGB (179, 132, 255));
    }

    // Minimal etched legends below the signal bays.
    g.setColour (muted.withAlpha (0.62f));
    g.setFont (juce::Font (juce::FontOptions ("Arial", 7.0f, juce::Font::bold)));
    g.drawText ("NOCTURNE FX  •  ANALOG-INSPIRED PROCESSING",
                30, 882, 500, 10, juce::Justification::left);


}

#if JucePlugin_Build_Standalone
void NOCTURNEFXAudioProcessorEditor::mouseDown (const juce::MouseEvent& event)
{
    // The empty upper strip doubles as a drag handle if the native title bar
    // is obscured or positioned outside the visible desktop area.
    if (event.y <= 54)
        if (auto* window = getTopLevelComponent())
        {
            standaloneWindowDragOffset = event.getScreenPosition() - window->getScreenPosition();
            draggingStandaloneWindow = true;
        }
}

void NOCTURNEFXAudioProcessorEditor::mouseDrag (const juce::MouseEvent& event)
{
    if (draggingStandaloneWindow)
        if (auto* window = getTopLevelComponent())
            window->setTopLeftPosition (event.getScreenPosition() - standaloneWindowDragOffset);
}

void NOCTURNEFXAudioProcessorEditor::mouseUp (const juce::MouseEvent&)
{
    draggingStandaloneWindow = false;

}
#endif

void NOCTURNEFXAudioProcessorEditor::resized()
{
    if (! layoutReady)
        return;

    // Refuse to lay out a partially initialized control tree. This is a
    // defensive barrier against null child components during host editor creation.
    for (const auto& control : sliders) if (control == nullptr) return;
    for (const auto& control : labels) if (control == nullptr) return;
    for (const auto& control : bypassButtons) if (control == nullptr) return;
    for (const auto& control : modeSelectors) if (control == nullptr) return;
    for (const auto& control : heavySliders) if (control == nullptr) return;
    for (const auto& control : heavyLabels) if (control == nullptr) return;
    for (const auto& control : heavyBypassButtons) if (control == nullptr) return;
    for (const auto& control : heavySelectors) if (control == nullptr) return;
#if defined(__x86_64__) && JUCE_MAC
    for (const auto& control : voiceTextureModeSelectors) if (control == nullptr) return;
#endif
    const float sx = static_cast<float> (getWidth()) / 1280.0f;
    const float sy = static_cast<float> (getHeight()) / 900.0f;
    auto place = [sx, sy] (juce::Component& c, int x, int y, int w, int h)
    {
        c.setBounds (juce::roundToInt (x * sx), juce::roundToInt (y * sy),
                     juce::jmax (1, juce::roundToInt (w * sx)), juce::jmax (1, juce::roundToInt (h * sy)));
    };
    const int panelTop = 150;
    const std::array<int, 5> bayX { 22, 264, 528, 742, 1006 };
    const std::array<int, 5> bayW { 230, 252, 202, 252, 252 };
    const std::array<int, 5> counts { 2, 3, 4, 6, 3 };
    const std::array<int, 5> starts { 0, 2, 27, 5, 11 };

    for (int module = 0; module < 5; ++module)
    {
        const int x = bayX[(size_t) module];
        const int width = bayW[(size_t) module];
        const int count = counts[(size_t) module];
        const int columns = module == 0 ? 2 : (module == 2 ? 3 : 3);
        const int cell = (width - 28) / columns;
        for (int j = 0; j < count; ++j)
        {
            const int index = starts[(size_t) module] + j;
            const int col = module == 0 ? j : (module == 2 ? j : j % 3);
            const int row = module == 3 ? j / 3 : 0;
            const int centre = x + 14 + col * cell + cell / 2;
            // Keep the first row of every Effects bay level with Drive.
            // Tape Echo uses a second, equally spaced row for its six controls.
            const int labelY = panelTop + 205 + row * 185;
            const int sliderY = panelTop + 223 + row * 185;
            const int sliderW = module == 0 ? 88 : (module == 2 ? 56 : 68);
            const int sliderH = 150;
            const int labelW = module == 2 ? 56 : sliderW;
            place (*labels[(size_t) index], centre - labelW / 2, labelY, labelW, 18);
            place (*sliders[(size_t) index], centre - sliderW / 2, sliderY, sliderW, sliderH);
        }
    }

    bypassButtons[0]->setVisible (false); // Legacy Preamp bypass retained for session compatibility; no Preamp stage remains.
    for (int i = 1; i < 5; ++i) bypassButtons[(size_t) i]->setVisible (currentPage == 0);
    bypassButtons[7]->setVisible (currentPage == 0);
    for (int i = 5; i < 7; ++i) bypassButtons[(size_t) i]->setVisible (currentPage == 2);
    for (int module = 0; module < 5; ++module)
    {
        const int x = bayX[(size_t) module]; const int width = bayW[(size_t) module];
        place (*bypassButtons[(size_t) module], x + width - 99, panelTop + 17, 86, 27);
    }
    place (*bypassButtons[7], bayX[0] + bayW[0] - 99, panelTop + 17, 86, 27);
    // Drive controls use the wider first bay with balanced spacing.
    place (*labels[37], bayX[0] + 20, panelTop + 205, 88, 18);
    place (*sliders[37], bayX[0] + 20, panelTop + 223, 88, 150);
    place (*labels[38], bayX[0] + 122, panelTop + 205, 88, 18);
    place (*sliders[38], bayX[0] + 122, panelTop + 223, 88, 150);
    place (*labels[32], bayX[1] + 26, panelTop + 506, 78, 18); place (*sliders[32], bayX[1] + 26, panelTop + 524, 78, 142);
    place (*labels[33], bayX[1] + 148, panelTop + 506, 78, 18); place (*sliders[33], bayX[1] + 148, panelTop + 524, 78, 142);

    place (*labels[34], bayX[4] + 18, panelTop + 470, 68, 18); place (*sliders[34], bayX[4] + 18, panelTop + 488, 68, 142);
    place (*labels[35], bayX[4] + 92, panelTop + 470, 68, 18); place (*sliders[35], bayX[4] + 92, panelTop + 488, 68, 142);
    place (*labels[36], bayX[4] + 166, panelTop + 470, 68, 18); place (*sliders[36], bayX[4] + 166, panelTop + 488, 68, 142);

    // Flanger: three controls across the top, with Mix centered beneath them.
    const std::array<int, 3> flangerTopIndices { 27, 28, 29 };
    for (int j = 0; j < 3; ++j)
    {
        const int centre = bayX[2] + 37 + j * 64;
        const int index = flangerTopIndices[(size_t) j];
        place (*labels[(size_t) index], centre - 28, panelTop + 205, 56, 18);
        place (*sliders[(size_t) index], centre - 28, panelTop + 223, 56, 145);
    }
    place (*labels[30], bayX[2] + 67, panelTop + 390, 68, 18);
    place (*sliders[30], bayX[2] + 67, panelTop + 408, 68, 150);
    for (int i = 27; i <= 30; ++i)
    {
        labels[(size_t) i]->setVisible (currentPage == 0);
        sliders[(size_t) i]->setVisible (currentPage == 0);
    }

    // Overdrive replaces Pick Attack in the first Effects bay.
    for (int i = 37; i <= 38; ++i)
    {
        labels[(size_t) i]->setVisible (currentPage == 0);
        sliders[(size_t) i]->setVisible (currentPage == 0);
    }

    // Tone page: Tremolo (32-33), EQ (34-36), Pick Attack (23).
    const std::array<int, 6> toneIndices { 32, 33, 34, 35, 36, 23 };
    const std::array<int, 3> toneX { 48, 464, 880 };
    const std::array<int, 3> toneCounts { 2, 3, 1 };
    int toneIndex = 0;
    for (int module = 0; module < 3; ++module)
    {
        const int count = toneCounts[(size_t) module];
        const int cardX = toneX[(size_t) module];
        const int cellWidth = 308 / count;
        for (int j = 0; j < count; ++j)
        {
            const int index = toneIndices[(size_t) toneIndex++];
            const int centre = cardX + 22 + j * cellWidth + cellWidth / 2;
            if (index == 23)
            {
                // Pick Attack shares a level row with Compressor Amount.
                place (*labels[(size_t) index], 914, 438, 116, 20);
                place (*sliders[(size_t) index], 914, 458, 116, 190);
            }
            else
            {
                place (*labels[(size_t) index], centre - 48, 438, 96, 20);
                place (*sliders[(size_t) index], centre - 58, 458, 116, 210);
            }
        }
    }
    place (*bypassButtons[5], 166, 716, 116, 30);
    place (*bypassButtons[6], 582, 716, 116, 30);
    for (int i = 0; i < static_cast<int> (toneIndices.size()); ++i)
    {
        const int index = toneIndices[(size_t) i];
        labels[(size_t) index]->setVisible (currentPage == 2);
        sliders[(size_t) index]->setVisible (currentPage == 2);
    }
    // The complete compressor module now sits inside the Pick Attack card.
    labels[31]->setVisible (currentPage == 2);
    sliders[31]->setVisible (currentPage == 2);
    place (*labels[31], 1080, 438, 116, 20);
    place (*sliders[31], 1080, 458, 116, 190);
    compressorButton.setVisible (currentPage == 2);
    place (compressorButton, 900, 716, 306, 30);

    // Align the Space reverb selector with the Character selector in Chorus.
    reverbTypeLabel.setVisible (currentPage == 0);
    reverbTypeSelector.setVisible (currentPage == 0);
    place (reverbTypeLabel, bayX[4] + 20, 548, 212, 15);
    place (reverbTypeSelector, bayX[4] + 18, 564, 216, 32);

    // Ping-pong belongs to the Tape Echo bay on the Effects page only.
    pingPongButton.setVisible (currentPage == 0);
    place (pingPongButton, bayX[3] + bayW[3] - 99, panelTop + 17 + 27 + 8, 86, 27);

    // All instrument and voicing dropdowns live together on the Settings page.
    const std::array<int, 6> selectorX { 78, 475, 872, 78, 475, 872 };
    const std::array<int, 6> selectorY { 342, 342, 342, 530, 530, 530 };
    // Keep the IR status and user-import controls on NAM Profiles; the factory IR
    // selector itself sits directly below the AMP model selector on the Heavy page.
    cabinetIrNameLabel.setVisible (currentPage == 5);
    // Mirror the NAM profile controls in the adjacent Cabinet IR card.
    // Both cards use the same left inset and vertical control rhythm.
    place (cabinetIrNameLabel, 485, 526, 320, 58);
    factoryIrSelector.setVisible (currentPage == 4);
    place (factoryIrSelector, 64, 405, 180, 28);
    importCabinetIrButton.setVisible (currentPage == 5);
    cabinetIrEnabledButton.setVisible (currentPage == 5);
    place (importCabinetIrButton, 485, 400, 220, 42);
    place (cabinetIrEnabledButton, 485, 468, 160, 36);
    importNamModelButton.setVisible (currentPage == 5);
    namModelEnabledButton.setVisible (currentPage == 5);
    namModelNameLabel.setVisible (currentPage == 5);
    place (importNamModelButton, 88, 400, 220, 42);
    place (namModelEnabledButton, 88, 468, 160, 36);
    place (namModelNameLabel, 88, 526, 320, 58);
    for (int i = 0; i < 6; ++i)
    {
#if defined(__x86_64__) && JUCE_MAC
        const bool replacedControl = (i == 1 || i == 3);
        modeSelectors[(size_t) i]->setVisible (currentPage == 3 && ! replacedControl && ! tunerOpen);
#else
        modeSelectors[(size_t) i]->setVisible (currentPage == 3 && ! tunerOpen);
#endif
        place (*modeSelectors[(size_t) i], selectorX[(size_t) i], selectorY[(size_t) i], 310, 38);
    }
#if defined(__x86_64__) && JUCE_MAC
    for (int i = 0; i < 3; ++i)
    {
        voiceTextureModeSelectors[static_cast<size_t> (i)]->setVisible (currentPage == 1);
        const std::array<int, 3> modeX { 580, 750, 920 };
        place (*voiceTextureModeSelectors[static_cast<size_t> (i)], modeX[static_cast<size_t> (i)], 209, 155, 28);
    }
    // Tuner occupies the former Bass VI slot; transpose occupies the former Space Tail slot.
    transposeLabel.setVisible (false);
    transposeSlider.setVisible (currentPage == 3 && ! tunerOpen);
    // Centre the smaller knob in the lower portion of its Settings card.
    // No extra TRANSPOSE / semitone caption: the card title already identifies it.
    place (transposeSlider, selectorX[3] + 128, selectorY[3] - 10, 94, 84);
    tunerButton.setVisible (currentPage == 3);
    place (tunerButton, selectorX[1] + 65, selectorY[1] - 3, 180, 42);
    if (tunerOpen) place (tunerButton, 1010, 286, 160, 34);
#endif
    freezeButton.setVisible (currentPage == 1);
    voiceBypassButton.setVisible (currentPage == 1);
    cassetteButton.setVisible (currentPage == 0);
    place (voiceBypassButton, 1008, 174, 148, 30);
#if defined(__x86_64__) && JUCE_MAC
    voicePresetSelector.setVisible (currentPage == 1);
    place (voicePresetSelector, 580, 174, 165, 30);
    voiceModeSelector.setVisible (currentPage == 1);
    place (voiceModeSelector, 758, 174, 236, 30);
    voiceOutputLabel.setVisible (currentPage == 1);
    voiceOutputSlider.setVisible (currentPage == 1);
    place (voiceOutputLabel, 48 + 5 * 197 + 26, 515, 144, 18);
    place (voiceOutputSlider, 48 + 5 * 197 + 30, 530, 136, 150);
#endif
    place (freezeButton, 1090, 209, 112, 28);
    place (cassetteButton, bayX[4] + bayW[4] - 99, panelTop + 17 + 27 + 8, 86, 27);

    // Replace the former voice-generation controls on this page only.
    for (int index : { 15, 16, 17, 18, 19, 20, 21, 22, 24, 25, 26 })
    {
        labels[(size_t) index]->setVisible (false);
        sliders[(size_t) index]->setVisible (false);
    }
    freezeButton.setVisible (false);
    voiceBypassButton.setVisible (false);
    modulationGlobalBypassButton.setVisible (currentPage == 1);
    place (modulationGlobalBypassButton, 1008, 202, 168, 32);
#if defined(__x86_64__) && JUCE_MAC
    voicePresetSelector.setVisible (false);
    voiceModeSelector.setVisible (false);
    voiceOutputLabel.setVisible (false);
    voiceOutputSlider.setVisible (false);
    for (auto& selector : voiceTextureModeSelectors) selector->setVisible (false);
#endif
    for (int module = 0; module < 6; ++module)
    {
        const int x = 38 + module * 201;
        modulationModuleButtons[(size_t) module].setVisible (currentPage == 1);
        place (modulationModuleButtons[(size_t) module], x + 12, 518, 174, 30);
        for (int control = 0; control < 2; ++control)
        {
            auto& labelPtr = modulationModuleLabels[(size_t) module][(size_t) control];
            auto& sliderPtr = modulationModuleSliders[(size_t) module][(size_t) control];
            // Defensive: resized() can run during construction; never dereference
            // a modulation control before its unique_ptr has been populated.
            if (labelPtr == nullptr || sliderPtr == nullptr)
                continue;
            auto& label = *labelPtr;
            auto& slider = *sliderPtr;
            label.setVisible (currentPage == 1);
            slider.setVisible (currentPage == 1);
            const int cx = x + (control == 0 ? 50 : 128);
            place (label, cx - 36, 562, 72, 16);
            place (slider, cx - 39, 576, 78, 138);
        }
    }

    // Four navigation links are balanced beneath the central wordmark.
    place (effectsPageButton, 315, 88, 150, 32);
    place (voicePageButton, 475, 88, 170, 32);
    place (tonePageButton, 655, 88, 150, 32);
    place (heavyPageButton, 815, 88, 150, 32);
    place (settingsPageButton, 1000, 66, 76, 76);
    place (savePresetButton, 1110, 66, 76, 76);
#if JucePlugin_Build_Standalone
    place (exitStandaloneButton, 1202, 88, 60, 32);
#endif
    effectsPageButton.setToggleState (currentPage == 0, juce::dontSendNotification);
    voicePageButton.setToggleState (currentPage == 1, juce::dontSendNotification);
    tonePageButton.setToggleState (currentPage == 2, juce::dontSendNotification);
    heavyPageButton.setToggleState (currentPage == 4, juce::dontSendNotification);


    // Heavy page: three independent bypassable blocks with their own controls.
    for (int i = 0; i < 11; ++i)
    {
        heavyLabels[(size_t) i]->setVisible (currentPage == 4);
        heavySliders[(size_t) i]->setVisible (currentPage == 4);
    }
    heavyMasterButton.setVisible (currentPage == 4);
    place (heavyMasterButton, 850, 174, 150, 30);
    for (int i = 0; i < 3; ++i)
    {
        heavyBypassButtons[(size_t) i]->setVisible (currentPage == 4);
        place (*heavyBypassButtons[(size_t) i], 42 + i * 405 + 220, 365, 142, 28);
    }
    for (int i = 0; i < 4; ++i)
    {
        heavySelectors[(size_t) i]->setVisible (currentPage == 4);
        if (i == 0)
            place (*heavySelectors[(size_t) i], 64, 365, 180, 28);
        else if (i == 1)
            place (*heavySelectors[(size_t) i], 469, 360, 180, 34);
        else if (i == 2)
            place (*heavySelectors[(size_t) i], 1015, 174, 205, 34);
        else
            place (*heavySelectors[(size_t) i], 469, 402, 180, 32);
    }
    namLoaderArtworkButton.setVisible (currentPage == 4);
    namLoaderLinkLabel.setVisible (currentPage == 4);
    // Keep the NAM shortcut aligned with the AMP selector and make the artwork
    // substantially larger so the clickable artwork is clearly visible.
    place (namLoaderArtworkButton, 64, 640, 150, 90);
    place (namLoaderLinkLabel, 224, 665, 180, 38);

    // Centre the Heavy controls within their respective section cards.
    // The Fuzz Engine's four controls share one balanced, centred row.
    // Cabinet / Doom has three controls across the top and Heavy Blend centred below.
    const std::array<int, 11> heavyX { 142, 324, 503, 593, 899, 995, 1091, 1187, 1043, 683, 773 };
    for (int i = 0; i < 11; ++i)
    {
        const bool heavyBlend = (i == 8);
        const int controlWidth = heavyBlend ? 56 : 72;
        const int labelWidth = heavyBlend ? 86 : 74;
        const int labelY = heavyBlend ? 620 : 438;
        const int sliderY = heavyBlend ? 638 : 456;
        const int sliderHeight = heavyBlend ? 112 : 160;
        place (*heavyLabels[(size_t) i], heavyX[(size_t) i] - labelWidth / 2,
               labelY, labelWidth, 18);
        // Keep the numeric readout inside the same control bounds as the other sections.
        place (*heavySliders[(size_t) i], heavyX[(size_t) i] - controlWidth / 2,
               sliderY, controlWidth, sliderHeight);
    }

    // Modulation macro selectors belong to the Effects page.
    modulationCharacterLabel.setVisible (currentPage == 0);
    modulationCharacterSelector.setVisible (currentPage == 0);
    modulationTargetLabel.setVisible (currentPage == 0);
    modulationTargetSelector.setVisible (currentPage == 0);
    place (modulationCharacterLabel, 282, 548, 216, 15);
    place (modulationCharacterSelector, 282, 564, 216, 32);
    place (modulationTargetLabel, 282, 603, 216, 15);
    place (modulationTargetSelector, 282, 619, 216, 32);

    for (int i = 32; i <= 36; ++i)
    {
        labels[(size_t) i]->setVisible (currentPage == 2);
        sliders[(size_t) i]->setVisible (currentPage == 2);
    }
    labels[23]->setVisible (currentPage == 2);
    sliders[23]->setVisible (currentPage == 2);
    // The legacy VOX LAB / secondary texture knobs were replaced by the six
    // independent modulation modules. Keep their old controls hidden so they
    // cannot render underneath the new Depth / Rate controls.
    const std::array<int, 11> retiredVoiceControlIndices { 15, 16, 17, 18, 19, 20, 21, 22, 24, 25, 26 };
    for (const int index : retiredVoiceControlIndices)
    {
        labels[(size_t) index]->setVisible (false);
        sliders[(size_t) index]->setVisible (false);
    }
    for (int i = 0; i < 15; ++i)
    {
        const bool visible = (i == 14) ? currentPage == 3 : (currentPage == 0 && i > 1);
        labels[(size_t) i]->setVisible (visible);
        sliders[(size_t) i]->setVisible (visible);
    }
    place (*labels[14], 490, 708, 150, 18);
    place (*sliders[14], 490, 735, 310, 72);
    // Preset selection is global and sits beneath the page navigation.
    presetSelector.setVisible (currentPage == 0);
    place (presetSelector, 460, 116, 360, 42);
}

void NOCTURNEFXAudioProcessorEditor::refreshKnobArtworkForBypass (const juce::String& bypassID)
{
    // The custom knob renderer reads the bypass parameter when it paints.
    // Repaint every slider tied to this bypass immediately after the button click.
    for (auto& slider : sliders)
        if (slider != nullptr
            && slider->getProperties()["bypassParameterID"].toString() == bypassID)
            slider->repaint();
}

void NOCTURNEFXAudioProcessorEditor::timerCallback()
{
#if defined(__x86_64__) && JUCE_MAC
    const bool voiceEngineEnabled = audioProcessor.parameters.getRawParameterValue ("voiceBypass")->load() < 0.5f;
    if (voiceBypassButton.getToggleState() != voiceEngineEnabled)
    {
        voiceBypassButton.setToggleState (voiceEngineEnabled, juce::dontSendNotification);
        voiceBypassButton.setButtonText (voiceEngineEnabled ? "VOICE ON" : "VOICE OFF");
        refreshKnobArtworkForBypass ("voiceBypass");
    }
    const int voiceMode = juce::jlimit (0, 3, juce::roundToInt (
        audioProcessor.parameters.getRawParameterValue ("synthMode")->load()));
    if (voiceMode != displayedVoiceMode)
    {
        voiceModeSelector.setSelectedItemIndex (voiceMode, juce::dontSendNotification);
        if (voiceModeSelector.onChange) voiceModeSelector.onChange();
    }
    if (currentPage == 3 && tunerOpen)
        repaint (juce::Rectangle<int> (juce::roundToInt (330.0f * getWidth() / 1280.0f),
                                       juce::roundToInt (330.0f * getHeight() / 900.0f),
                                       juce::roundToInt (620.0f * getWidth() / 1280.0f),
                                       juce::roundToInt (300.0f * getHeight() / 900.0f)));
#endif
    static constexpr std::array<const char*, 8> bypassParameterIDs {
        "preampBypass", "chorusBypass", "flangerBypass", "delayBypass", "spaceBypass",
        "tremoloBypass", "eqBypass", "overdriveBypass"
    };
    for (size_t i = 0; i < bypassButtons.size(); ++i)
    {
        auto& button = *bypassButtons[i];
        const auto* parameter = audioProcessor.parameters.getRawParameterValue (bypassParameterIDs[i]);
        const bool isBypassed = parameter != nullptr && parameter->load() > 0.5f;
        const auto label = isBypassed ? "BYPASS" : "ACTIVE";
        if (button.getToggleState() != isBypassed)
        {
            button.setToggleState (isBypassed, juce::dontSendNotification);
            refreshKnobArtworkForBypass (bypassParameterIDs[i]);
        }
        if (button.getButtonText() != label)
            button.setButtonText (label);
    }
    const bool compressorBypassed =
        audioProcessor.parameters.getRawParameterValue ("compressorBypass")->load() > 0.5f;
    if (compressorButton.getToggleState() != compressorBypassed)
        compressorButton.setToggleState (compressorBypassed, juce::dontSendNotification);
    compressorButton.setButtonText (compressorBypassed ? "COMP OFF" : "COMP ON");
    // Display the latest input and output signal levels directly, with no
    // attack/release smoothing or peak-hold behavior.
    for (int ch = 0; ch < 2; ++ch)
    {
        displayedInputLevel[(size_t) ch] =
            audioProcessor.inputLevel[(size_t) ch].exchange (0.0f, std::memory_order_relaxed);
        displayedOutputLevel[(size_t) ch] =
            audioProcessor.outputLevel[(size_t) ch].exchange (0.0f, std::memory_order_relaxed);
    }
    for (size_t i = 0; i < displayedVoiceWaveform.size(); ++i)
        displayedVoiceWaveform[i] =
            audioProcessor.voiceWaveform[i].load (std::memory_order_relaxed);
#if defined(__x86_64__) && JUCE_MAC
    for (size_t i = 0; i < displayedProcessedVoiceWaveform.size(); ++i)
        displayedProcessedVoiceWaveform[i] =
            audioProcessor.processedVoiceWaveform[i].load (std::memory_order_relaxed);
#endif
    ++visualizerFrame;

    if (currentPage == 0 || currentPage == 1)
    {
        // paint() uses a 1280x900 design-space transform, but repaint()
        // expects coordinates in the actual resized component space.
        const float sx = static_cast<float> (getWidth()) / 1280.0f;
        const float sy = static_cast<float> (getHeight()) / 900.0f;
        if (currentPage == 0)
        {
            repaint (juce::roundToInt (20.0f * sx), juce::roundToInt (790.0f * sy),
                     juce::roundToInt (190.0f * sx), juce::roundToInt (75.0f * sy));
            repaint (juce::roundToInt (440.0f * sx), juce::roundToInt (818.0f * sy),
                     juce::roundToInt (372.0f * sx), juce::roundToInt (58.0f * sy));
        }
        else
            repaint (juce::roundToInt (35.0f * sx), juce::roundToInt (245.0f * sy),
                     juce::roundToInt (1210.0f * sx), juce::roundToInt (255.0f * sy));
    }
}

void NOCTURNEFXAudioProcessorEditor::setPage (int page)
{
    currentPage = juce::jlimit (0, 5, page);
    if (currentPage != 3) { tunerOpen = false; tunerButton.setButtonText ("OPEN TUNER"); audioProcessor.tunerAnalysisEnabled.store (false, std::memory_order_relaxed); }
    resized();
    repaint();
}

void NOCTURNEFXAudioProcessorEditor::refreshPresetList()
{
    changingPresetList = true;
    presetSelector.clear();
    presetFiles.clear();

    const std::array<juce::String, 9> factoryNames { "Cold Concrete", "Midnight Chorus",
        "Distant Signal", "Rusty Tape", "Blackout Hall", "Post-Punk Clean",
        "Drowned Guitar", "Nocturnal Drive", "JC-120 Clean" };
    presetSelector.addSectionHeading ("FACTORY PRESETS");
    for (int i = 0; i < static_cast<int> (factoryNames.size()); ++i)
        presetSelector.addItem (factoryNames[static_cast<size_t> (i)], i + 1);

    const std::array<juce::String, 5> bassNames { "Midnight Plectrum", "Cold Wire",
        "Concrete Pulse", "Black Glass Bass", "Afterhours Motorik" };
    presetSelector.addSeparator();
    presetSelector.addSectionHeading ("BASS PRESETS");
    for (int i = 0; i < static_cast<int> (bassNames.size()); ++i)
        presetSelector.addItem (bassNames[static_cast<size_t> (i)], 20 + i);

    auto addPresetFiles = [this] (const juce::String& heading, const juce::File& folder)
    {
        juce::Array<juce::File> files;
        if (folder.isDirectory())
            folder.findChildFiles (files, juce::File::findFiles, false, "*.xml");
        files.sort();
        if (files.isEmpty())
            return;
        if (heading.isNotEmpty())
        {
            presetSelector.addSeparator();
            presetSelector.addSectionHeading (heading);
        }
        for (const auto& file : files)
        {
            const int itemId = 1000 + static_cast<int> (presetFiles.size());
            presetFiles.push_back (file);
            presetSelector.addItem (file.getFileNameWithoutExtension(), itemId);
        }
    };

    // Bass-folder XML files continue directly under the single BASS heading above.
    addPresetFiles ({}, presetFolder.getChildFile ("Bass"));
    addPresetFiles ("HEAVY / DOOMGAZE", presetFolder.getChildFile ("Heavy"));

    // Each expansion collection gets its own named heading. Install a pack by
    // extracting its XML files into Expansion Packs/<Collection Name>/.
    const auto expansionsRoot = presetFolder.getChildFile ("Expansion Packs");
    juce::Array<juce::File> expansionFolders;
    if (expansionsRoot.isDirectory())
        expansionsRoot.findChildFiles (expansionFolders, juce::File::findDirectories, false);
    expansionFolders.sort();
    presetSelector.addSeparator();
    presetSelector.addSectionHeading ("EXPANSION PACKS");
    for (const auto& folder : expansionFolders)
    {
        juce::Array<juce::File> files;
        folder.findChildFiles (files, juce::File::findFiles, false, "*.xml");
        if (! files.isEmpty())
        {
            files.sort();
            presetSelector.addSectionHeading (folder.getFileName());
            for (const auto& file : files)
            {
                const int itemId = 1000 + static_cast<int> (presetFiles.size());
                presetFiles.push_back (file);
                presetSelector.addItem (file.getFileNameWithoutExtension(), itemId);
            }
        }
    }

    // Backwards-compatible: XML presets saved in the original root folder
    // continue to appear under USER PRESETS.
    addPresetFiles ("USER PRESETS", presetFolder);
    presetSelector.setSelectedId (1, juce::dontSendNotification);
    changingPresetList = false;
}

void NOCTURNEFXAudioProcessorEditor::loadFactoryPreset (int index)
{
    applyFactoryPresetBaseline (audioProcessor.parameters);

    if (index == 8)
    {
        const std::array<std::pair<const char*, float>, 16> jc120 {{
            { "chorusRate", 0.28f }, { "chorusDepth", 0.42f }, { "chorusMix", 0.34f },
            { "delayTime", 360.0f }, { "delayFeedback", 0.18f }, { "delayMix", 0.10f },
            { "tapeSaturation", 0.0f }, { "tapeWow", 0.0f }, { "tapeFlutter", 0.0f },
            { "reverbSize", 0.46f }, { "reverbDamping", 0.62f }, { "reverbMix", 0.18f },
            { "output", 0.0f }, { "eqLow", -1.0f }, { "eqMid", 0.4f }, { "eqHigh", 1.2f }
        }};
        for (const auto& setting : jc120)
            if (auto* parameter = audioProcessor.parameters.getParameter (setting.first))
                parameter->setValueNotifyingHost (parameter->convertTo0to1 (setting.second));
        const std::array<std::pair<const char*, float>, 10> switches {{
            { "preampBypass", 1.0f }, { "chorusBypass", 0.0f }, { "flangerBypass", 1.0f },
            { "delayBypass", 1.0f }, { "spaceBypass", 1.0f }, { "overdriveBypass", 1.0f },
            { "eqBypass", 0.0f }, { "voiceBypass", 1.0f }, { "compressorBypass", 1.0f },
            { "tremoloBypass", 1.0f }
        }};
        for (const auto& setting : switches)
            if (auto* parameter = audioProcessor.parameters.getParameter (setting.first))
                parameter->setValueNotifyingHost (setting.second);
        if (auto* parameter = audioProcessor.parameters.getParameter ("synthMix")) parameter->setValueNotifyingHost (0.0f);
        if (auto* parameter = audioProcessor.parameters.getParameter ("tapePingPong")) parameter->setValueNotifyingHost (0.0f);
        return;
    }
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
    for (const auto* id : { "tapePingPong", "chorusBypass", "delayBypass", "spaceBypass", "synthMix" })
        if (auto* p = audioProcessor.parameters.getParameter (id))
            p->setValueNotifyingHost (0.0f);
    for (const auto* id : { "preampBypass", "voiceBypass" })
        if (auto* p = audioProcessor.parameters.getParameter (id))
            p->setValueNotifyingHost (1.0f);
}

void NOCTURNEFXAudioProcessorEditor::loadBassPreset (int index)
{
    // Five direct bass-guitar voicings aimed at post-punk: defined pick attack,
    // restrained saturation, controlled low end and optional chorus/delay.
    struct BassVoice
    {
        float drive, tone, chorusRate, chorusDepth, chorusMix;
        float delayTime, delayFeedback, delayMix;
        float tapeSat, reverbSize, reverbDamping, reverbMix;
        float eqLow, eqMid, eqHigh, compressor, overdrive;
    };
    static const std::array<BassVoice, 5> presets {{
        { .12f,.42f,.18f,.18f,.08f, 310,.16f,.06f,.12f,.30f,.68f,.08f, 2.8f,1.4f,-1.2f,.62f,.08f },
        { .08f,.34f,.12f,.10f,.04f, 280,.12f,.04f,.08f,.24f,.78f,.05f, 3.6f,2.0f,-1.8f,.70f,.04f },
        { .18f,.50f,.24f,.30f,.18f, 390,.22f,.10f,.22f,.42f,.58f,.12f, 2.2f,2.8f,-.8f,.58f,.14f },
        { .22f,.28f,.10f,.08f,.03f, 240,.10f,.03f,.30f,.22f,.82f,.04f, 4.0f,1.2f,-2.4f,.72f,.18f },
        { .10f,.58f,.32f,.22f,.12f, 460,.28f,.12f,.16f,.36f,.62f,.10f, 2.4f,2.2f,-.4f,.55f,.06f }
    }};
    if (! juce::isPositiveAndBelow (index, static_cast<int> (presets.size())))
        return;

    applyFactoryPresetBaseline (audioProcessor.parameters);
    const auto& p = presets[static_cast<size_t> (index)];
    auto setFloat = [this] (const char* id, float value)
    {
        if (auto* parameter = audioProcessor.parameters.getParameter (id))
            parameter->setValueNotifyingHost (parameter->convertTo0to1 (value));
    };
    auto setSwitch = [this] (const char* id, bool enabled)
    {
        if (auto* parameter = audioProcessor.parameters.getParameter (id))
            parameter->setValueNotifyingHost (enabled ? 1.0f : 0.0f);
    };

    setFloat ("drive", p.drive); setFloat ("tone", p.tone);
    setFloat ("chorusRate", p.chorusRate); setFloat ("chorusDepth", p.chorusDepth);
    setFloat ("chorusMix", p.chorusMix); setFloat ("delayTime", p.delayTime);
    setFloat ("delayFeedback", p.delayFeedback); setFloat ("delayMix", p.delayMix);
    setFloat ("tapeSaturation", p.tapeSat); setFloat ("tapeWow", .02f);
    setFloat ("tapeFlutter", .01f); setFloat ("reverbSize", p.reverbSize);
    setFloat ("reverbDamping", p.reverbDamping); setFloat ("reverbMix", p.reverbMix);
    setFloat ("eqLow", p.eqLow); setFloat ("eqMid", p.eqMid); setFloat ("eqHigh", p.eqHigh);
    setFloat ("compressorAmount", p.compressor); setFloat ("overdriveGain", p.overdrive);
    setFloat ("overdriveTone", .38f); setFloat ("output", 0.0f);
    setFloat ("bassMix", 0.0f); setFloat ("bassDrive", 0.0f);
    setFloat ("heavyMix", 0.0f);

    setSwitch ("preampBypass", false); setSwitch ("chorusBypass", p.chorusMix < .01f);
    setSwitch ("delayBypass", p.delayMix < .01f); setSwitch ("spaceBypass", p.reverbMix < .01f);
    setSwitch ("compressorBypass", false); setSwitch ("eqBypass", false);
    setSwitch ("overdriveBypass", p.overdrive < .02f); setSwitch ("flangerBypass", true);
    setSwitch ("tremoloBypass", true); setSwitch ("voiceBypass", true);
    setSwitch ("freezeEnabled", false); setSwitch ("cassetteMode", false);
    setSwitch ("tapePingPong", false); setSwitch ("heavyEnabled", false);
    setSwitch ("heavyAmpBypass", true); setSwitch ("heavyFuzzBypass", true);
    setSwitch ("heavyCabinetBypass", true); setSwitch ("cabinetIrEnabled", false);
    setSwitch ("namModelEnabled", false);
    if (auto* parameter = audioProcessor.parameters.getParameter ("bassMode"))
        parameter->setValueNotifyingHost (parameter->convertTo0to1 (0.0f));
    if (auto* parameter = audioProcessor.parameters.getParameter ("combMode"))
        parameter->setValueNotifyingHost (parameter->convertTo0to1 (0.0f));
}

void NOCTURNEFXAudioProcessorEditor::saveUserPreset()
{
    if (presetFolder.createDirectory().failed())
    {
        juce::AlertWindow::showMessageBoxAsync (juce::AlertWindow::WarningIcon,
            "NOCTURNE FX", "Could not access the user preset folder:\n" + presetFolder.getFullPathName());
        return;
    }

    // Keep the asynchronous chooser alive until the native save dialog calls back.
    auto chooser = std::make_shared<juce::FileChooser> (
        "Save NOCTURNE FX preset", presetFolder, "*.xml");

    chooser->launchAsync (juce::FileBrowserComponent::saveMode
                          | juce::FileBrowserComponent::canSelectFiles,
        [this, chooser] (const juce::FileChooser& result)
        {
            const auto selectedFile = result.getResult();
            if (selectedFile == juce::File())
                return;

            const auto destination = selectedFile.hasFileExtension ("xml")
                ? selectedFile : selectedFile.withFileExtension ("xml");

            auto state = audioProcessor.parameters.copyState();
            state.setProperty ("cabinetIrPath", audioProcessor.parameters.state.getProperty ("cabinetIrPath"), nullptr);
            state.setProperty ("namModelPath", audioProcessor.parameters.state.getProperty ("namModelPath"), nullptr);
            std::unique_ptr<juce::XmlElement> xml (state.createXml());
            if (xml == nullptr || ! destination.replaceWithText (xml->toString()))
            {
                juce::AlertWindow::showMessageBoxAsync (juce::AlertWindow::WarningIcon,
                    "NOCTURNE FX", "The preset could not be saved. Please check folder permissions.");
                return;
            }

            refreshPresetList();
            for (size_t i = 0; i < presetFiles.size(); ++i)
                if (presetFiles[i] == destination)
                {
                    presetSelector.setSelectedId (1000 + static_cast<int> (i), juce::dontSendNotification);
                    break;
                }
        });
}
