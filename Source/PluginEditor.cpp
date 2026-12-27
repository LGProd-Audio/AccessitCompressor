#include "PluginEditor.h"
#include <cmath>

void AccessitKnobLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                                float sliderPos, float startAngle, float endAngle, juce::Slider& slider)
{
    auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (18.0f);
    auto radius = std::min (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    auto center = bounds.getCentre();
    auto angle  = startAngle + sliderPos * (endAngle - startAngle);
    bool isHovered = slider.isMouseOverOrDragging();

    g.setColour (juce::Colours::black.withAlpha (0.72f));
    g.fillEllipse (center.x - radius + 3.0f, center.y - radius + 5.5f, radius * 2.0f, radius * 2.0f);

    g.setGradientFill (juce::ColourGradient (
        isHovered ? juce::Colour (0xff363331) : juce::Colour (0xff2b2928),
        center.x - radius * 0.55f, center.y - radius * 0.55f,
        juce::Colour (0xff0f0e0e), center.x + radius, center.y + radius, true));
    g.fillEllipse (center.x - radius, center.y - radius, radius * 2.0f, radius * 2.0f);

    g.setColour (juce::Colour (0xff4d4945));
    g.drawEllipse (center.x - radius, center.y - radius, radius * 2.0f, radius * 2.0f, 1.5f);
    g.setColour (juce::Colours::black.withAlpha (0.45f));
    g.drawEllipse (center.x - radius + 4.0f, center.y - radius + 4.0f, (radius - 4.0f) * 2.0f, (radius - 4.0f) * 2.0f, 1.0f);

    juce::Path pointer;
    pointer.addRoundedRectangle (-1.8f, -radius + 2.5f, 3.6f, radius * 0.78f, 1.5f);
    pointer.applyTransform (juce::AffineTransform::rotation (angle).translated (center.x, center.y));
    g.setColour (isHovered ? juce::Colour (0xfff04332) : juce::Colour (0xffd93829));
    g.fillPath (pointer);
}

void MiniTrimKnobLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                                float sliderPos, float startAngle, float endAngle, juce::Slider& slider)
{
    auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (3.0f);
    auto radius = std::min (bounds.getWidth(), bounds.getHeight()) * 0.5f;
    auto center = bounds.getCentre();
    auto angle  = startAngle + sliderPos * (endAngle - startAngle);
    bool isHovered = slider.isMouseOverOrDragging();

    g.setColour (juce::Colours::black.withAlpha (0.6f));
    g.fillEllipse (center.x - radius + 1.0f, center.y - radius + 2.0f, radius * 2.0f, radius * 2.0f);
    g.setColour (isHovered ? juce::Colour (0xff3a3531) : juce::Colour (0xff24211e));
    g.fillEllipse (center.x - radius, center.y - radius, radius * 2.0f, radius * 2.0f);
    g.setColour (juce::Colour (0xff595047));
    g.drawEllipse (center.x - radius, center.y - radius, radius * 2.0f, radius * 2.0f, 1.0f);

    juce::Path pointer;
    pointer.addRoundedRectangle (-1.2f, -radius + 1.5f, 2.4f, radius * 0.75f, 1.0f);
    pointer.applyTransform (juce::AffineTransform::rotation (angle).translated (center.x, center.y));
    g.setColour (juce::Colour (0xffe8b931));
    g.fillPath (pointer);
}

void VintageToggleLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button, bool isMouseOver, bool isButtonDown)
{
    auto bounds = button.getLocalBounds().toFloat();
    bool isBypassed = button.getToggleState();
    auto btnArea = bounds.withSizeKeepingCentre (38.0f, 34.0f);

    g.setColour (juce::Colour (0xff0d0c0b));
    g.fillRoundedRectangle (btnArea.expanded (3.0f), 4.0f);
    g.setColour (juce::Colour (0xff4d453d));
    g.drawRoundedRectangle (btnArea.expanded (3.0f), 4.0f, 1.2f);

    float pressOffset = (isBypassed || isButtonDown) ? 1.5f : 0.0f;
    auto cap = btnArea.reduced (pressOffset);

    g.setGradientFill (juce::ColourGradient (
        isBypassed ? juce::Colour (0xff241c18) : juce::Colour (0xff3b3129), cap.getX(), cap.getY(),
        isBypassed ? juce::Colour (0xff14100e) : juce::Colour (0xff211b17), cap.getX(), cap.getBottom(), false));
    g.fillRoundedRectangle (cap, 3.0f);

    g.setColour (juce::Colours::white.withAlpha (isBypassed ? 0.04f : (isMouseOver ? 0.20f : 0.10f)));
    g.drawRoundedRectangle (cap.reduced (0.5f), 3.0f, 1.0f);

    auto ledRect = cap.withSizeKeepingCentre (18.0f, 4.0f);
    g.setColour (isBypassed ? juce::Colour (0xffff5252) : juce::Colour (0xffffd740));
    g.fillRoundedRectangle (ledRect, 2.0f);

    g.setFont (juce::Font (10.5f, juce::Font::bold));
    auto inRect  = bounds.withHeight (14.0f).withY (1.0f);
    auto bypRect = bounds.withHeight (14.0f).withY (bounds.getHeight() - 15.0f);

    if (! isBypassed)
    {
        g.setColour (juce::Colour (0xffffd740).withAlpha (0.30f));
        g.fillRoundedRectangle (inRect.reduced (12.0f, 1.0f), 3.0f);
        g.setColour (juce::Colour (0xffffe066));
    }
    else
    {
        g.setColour (juce::Colour (0xff6b5d4d));
    }
    g.drawText ("IN", inRect, juce::Justification::centred);

    if (isBypassed)
    {
        g.setColour (juce::Colour (0xffff5252).withAlpha (0.30f));
        g.fillRoundedRectangle (bypRect.reduced (4.0f, 1.0f), 3.0f);
        g.setColour (juce::Colour (0xffff6b6b));
    }
    else
    {
        g.setColour (juce::Colour (0xff6b5d4d));
    }
    g.drawText ("BYPASS", bypRect, juce::Justification::centred);
}

void MiniSlideSwitchLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button, bool isMouseOver, bool)
{
    auto bounds = button.getLocalBounds().toFloat();
    bool is85Hz = button.getToggleState();

    g.setColour (juce::Colour (0xffb89b5e));
    g.setFont (juce::Font (8.5f, juce::Font::bold));
    g.drawText ("SC 85Hz", bounds.withHeight (11.0f).withY (0.0f), juce::Justification::centred);

    auto track = bounds.withTrimmedTop (12.0f).reduced (11.0f, 3.0f);
    g.setColour (juce::Colour (0xff120f0d));
    g.fillRoundedRectangle (track, 2.0f);
    g.setColour (juce::Colour (0xff4d4238));
    g.drawRoundedRectangle (track, 2.0f, 1.0f);

    float thumbW = track.getWidth() * 0.48f;
    float thumbX = is85Hz ? (track.getRight() - thumbW - 1.5f) : (track.getX() + 1.5f);
    auto thumb = juce::Rectangle<float> (thumbX, track.getY() + 1.5f, thumbW, track.getHeight() - 3.0f);

    g.setColour (is85Hz ? juce::Colour (0xffe8b931) : (isMouseOver ? juce::Colour (0xff8a7d70) : juce::Colour (0xff665b50)));
    g.fillRoundedRectangle (thumb, 1.5f);
}
AccessitCompressorAudioProcessorEditor::AccessitCompressorAudioProcessorEditor (AccessitCompressorAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setResizable (true, true);
    getConstrainer()->setFixedAspectRatio (680.0 / 230.0);
    setResizeLimits (510, 172, 1190, 402);
    setSize (680, 230);

    for (auto* s : { &inputSlider, &releaseSlider })
    {
        s->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        s->setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        s->setRotaryParameters (juce::MathConstants<float>::pi * 1.25f, juce::MathConstants<float>::pi * 2.75f, true);
        s->setDoubleClickReturnValue (true, s == &inputSlider ? 4.0 : 3.0);
        s->setVelocityBasedMode (false);
        s->setMouseDragSensitivity (160);
        s->setLookAndFeel (&knobLookAndFeel);
        addAndMakeVisible (s);
    }

    for (auto* ms : { &outputSlider, &mixSlider })
    {
        ms->setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        ms->setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        ms->setRotaryParameters (juce::MathConstants<float>::pi * 1.25f, juce::MathConstants<float>::pi * 2.75f, true);
        ms->setDoubleClickReturnValue (true, ms == &outputSlider ? 0.0 : 100.0);
        ms->setLookAndFeel (&miniKnobLookAndFeel);
        addAndMakeVisible (ms);
    }

    bypassToggle.setLookAndFeel (&toggleLookAndFeel);
    addAndMakeVisible (bypassToggle);

    scHpfToggle.setLookAndFeel (&scSwitchLookAndFeel);
    addAndMakeVisible (scHpfToggle);

    attackButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff1a1613));
    attackButton.setColour (juce::TextButton::textColourOffId, juce::Colour (0xffe8b931));
    attackButton.onClick = [this]
    {
        if (auto* param = audioProcessor.apvts.getParameter ("attack"))
        {
            int cur = static_cast<int> (std::round (audioProcessor.apvts.getRawParameterValue ("attack")->load()));
            int next = (cur + 1) % 3;
            param->setValueNotifyingHost (param->convertTo0to1 ((float) next));
        }
    };
    addAndMakeVisible (attackButton);

    inputAttachment   = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "input", inputSlider);
    releaseAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "release", releaseSlider);
    outputAttachment  = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "output", outputSlider);
    mixAttachment     = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (audioProcessor.apvts, "mix", mixSlider);
    bypassAttachment  = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (audioProcessor.apvts, "bypass", bypassToggle);
    scHpfAttachment   = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (audioProcessor.apvts, "schpf", scHpfToggle);

    startTimerHz (30);
}

AccessitCompressorAudioProcessorEditor::~AccessitCompressorAudioProcessorEditor()
{
    inputSlider.setLookAndFeel (nullptr);
    releaseSlider.setLookAndFeel (nullptr);
    outputSlider.setLookAndFeel (nullptr);
    mixSlider.setLookAndFeel (nullptr);
    bypassToggle.setLookAndFeel (nullptr);
    scHpfToggle.setLookAndFeel (nullptr);
}

void AccessitCompressorAudioProcessorEditor::mouseDown (const juce::MouseEvent& event)
{
    const float scale = (float) getWidth() / 680.0f;
    auto logoArea = juce::Rectangle<float> (14.0f * scale, 6.0f * scale, 200.0f * scale, 36.0f * scale);
    if (logoArea.contains (event.position))
        showPresetsMenu();
}

void AccessitCompressorAudioProcessorEditor::showPresetsMenu()
{
    juce::PopupMenu menu;
    menu.addSectionHeader ("Accessit 1979 Presets");
    menu.addItem (1, "Default 1979 Factory");
    menu.addSeparator();
    menu.addItem (2, "Lead Vocal");
    menu.addItem (3, "Spoken Word / Rap");
    menu.addItem (4, "Electric Bass (1979 Full-Band)");
    menu.addItem (5, "Acoustic Guitar");
    menu.addItem (6, "Electric Guitar Sustain");
    menu.addItem (7, "Snare Punch");
    menu.addItem (8, "Drum Room Parallel Smash");

    menu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (this),
                        [this] (int result)
                        {
                            if (result > 0)
                                audioProcessor.applyFactoryPreset (result);
                        });
}

void AccessitCompressorAudioProcessorEditor::timerCallback()
{
    displayedGrDb += (audioProcessor.currentGainReductionDb.load() - displayedGrDb) * 0.25f;

    float targetInAlpha   = inputSlider.isMouseOverOrDragging()   ? 1.0f : 0.0f;
    float targetRelAlpha  = releaseSlider.isMouseOverOrDragging() ? 1.0f : 0.0f;
    float targetTrimAlpha = (outputSlider.isMouseOverOrDragging() || mixSlider.isMouseOverOrDragging()) ? 1.0f : 0.0f;

    inputHudAlpha   += (targetInAlpha   - inputHudAlpha)   * 0.25f;
    releaseHudAlpha += (targetRelAlpha  - releaseHudAlpha) * 0.25f;
    trimHudAlpha    += (targetTrimAlpha - trimHudAlpha)    * 0.25f;

    int atkMode = static_cast<int> (std::round (audioProcessor.apvts.getRawParameterValue ("attack")->load()));
    attackButton.setButtonText (atkMode == 0 ? "ATK 0.5ms" : (atkMode == 2 ? "ATK 5.0ms" : "ATK 1.5ms"));

    repaint();
}
void AccessitCompressorAudioProcessorEditor::drawValueReadout (juce::Graphics& g, juce::Rectangle<float> area, const juce::String& text)
{
    g.setColour (juce::Colour (0xff120f0d).withAlpha (0.92f));
    g.fillRoundedRectangle (area, 3.0f);
    g.setColour (juce::Colour (0xffe8b931).withAlpha (0.65f));
    g.drawRoundedRectangle (area, 3.0f, 0.9f);
    g.setColour (juce::Colour (0xffffe066));
    g.setFont (juce::Font (10.5f, juce::Font::bold));
    g.drawText (text, area, juce::Justification::centred);
}

void AccessitCompressorAudioProcessorEditor::drawDialScale (juce::Graphics& g, juce::Point<float> center, float radius, bool isRelease)
{
    g.setColour (juce::Colour (0xffe8b931));
    g.setFont (juce::Font (12.0f, juce::Font::bold));
    float startA = juce::MathConstants<float>::pi * 1.25f, endA = juce::MathConstants<float>::pi * 2.75f;
    for (int i = 1; i <= 10; ++i)
    {
        float a = startA + ((float) (i - 1) / 9.0f) * (endA - startA) - juce::MathConstants<float>::halfPi;
        g.drawText (juce::String (i), juce::Rectangle<float> (center.x + std::cos (a) * radius - 10.0f, center.y + std::sin (a) * radius - 8.0f, 20.0f, 16.0f), juce::Justification::centred);
    }
    if (isRelease)
    {
        g.setFont (juce::Font (10.5f, juce::Font::bold));
        g.drawText ("FAST", juce::Rectangle<float> (center.x - radius - 14.0f, center.y + radius - 6.0f, 36.0f, 14.0f), juce::Justification::centred);
        g.drawText ("SLOW", juce::Rectangle<float> (center.x + radius - 22.0f, center.y + radius - 6.0f, 36.0f, 14.0f), juce::Justification::centred);
    }
}

void AccessitCompressorAudioProcessorEditor::drawVuMeter (juce::Graphics& g, juce::Rectangle<float> bounds)
{
    g.setColour (juce::Colour (0xff0e0e0e));
    g.fillRoundedRectangle (bounds, 4.0f);
    g.setColour (juce::Colour (0xff3a3836));
    g.drawRoundedRectangle (bounds, 4.0f, 2.0f);
    auto inner = bounds.reduced (7.0f);
    g.setColour (juce::Colour (0xff1a1918));
    g.fillRect (inner);

    auto pivot = juce::Point<float> (inner.getCentreX(), inner.getBottom() + 24.0f);
    float arcR = inner.getHeight() + 6.0f;
    juce::Path wArc, rArc;
    wArc.addCentredArc (pivot.x, pivot.y, arcR, arcR, 0.0f, -0.52f, 0.22f, true);
    rArc.addCentredArc (pivot.x, pivot.y, arcR, arcR, 0.0f, 0.22f, 0.52f, true);
    g.setColour (juce::Colours::lightgrey); g.strokePath (wArc, juce::PathStrokeType (2.8f));
    g.setColour (juce::Colour (0xffc9302c)); g.strokePath (rArc, juce::PathStrokeType (3.2f));

    g.setColour (juce::Colours::grey);
    g.setFont (juce::Font (9.5f, juce::Font::bold));
    g.drawText ("Accessit", inner.withHeight (13.0f).withTrimmedLeft (5.0f), juce::Justification::left);
    g.drawText ("VU", inner.withHeight (13.0f).withTrimmedRight (5.0f), juce::Justification::right);

    struct Mark { const char* l; float a; bool r; };
    Mark marks[] = { {"20",-0.48f,false},{"10",-0.32f,false},{"5",-0.16f,false},{"2",0.02f,false},{"0",0.22f,false},{"1",0.32f,true},{"2",0.41f,true},{"3",0.50f,true} };
    g.setFont (juce::Font (10.5f, juce::Font::bold));
    for (auto& m : marks)
    {
        g.setColour (m.r ? juce::Colour (0xffd94136) : juce::Colours::lightgrey);
        float a = m.a - juce::MathConstants<float>::halfPi;
        g.drawText (m.l, juce::Rectangle<float> (pivot.x + std::cos (a) * (arcR + 12.0f) - 10.0f, pivot.y + std::sin (a) * (arcR + 12.0f) - 7.0f, 20.0f, 14.0f), juce::Justification::centred);
    }

    float needleA = juce::jmap (juce::jlimit (-20.0f, 0.0f, displayedGrDb), -20.0f, 0.0f, -0.48f, 0.22f);
    juce::Path needle;
    needle.startNewSubPath (pivot);
    needle.lineTo (pivot.x + std::sin (needleA) * (arcR + 15.0f), pivot.y - std::cos (needleA) * (arcR + 15.0f));
    g.saveState();
    g.reduceClipRegion (inner.toNearestInt());
    g.setColour (juce::Colours::white);
    g.strokePath (needle, juce::PathStrokeType (2.0f));

    g.setGradientFill (juce::ColourGradient (juce::Colours::white.withAlpha (0.07f), inner.getX(), inner.getY(),
                                             juce::Colours::transparentWhite, inner.getCentreX(), inner.getBottom(), false));
    g.fillRect (inner);
    g.restoreState();
}

void AccessitCompressorAudioProcessorEditor::paint (juce::Graphics& g)
{
    const float scale = (float) getWidth() / 680.0f;
    g.addTransform (juce::AffineTransform::scale (scale));

    g.fillAll (juce::Colour (0xff141414));
    g.setColour (juce::Colour (0xffe8b931));
    g.setFont (juce::Font ("Arial Black", 24.0f, juce::Font::bold));
    g.drawText ("Accessit", 18, 8, 160, 32, juce::Justification::left);

    g.setColour (juce::Colour (0xff8c7642));
    g.setFont (juce::Font (9.5f, juce::Font::bold));
    g.drawText ("PRESETS", 142, 18, 65, 16, juce::Justification::left);

    g.setColour (juce::Colour (0xffe8b931));
    g.setFont (juce::Font ("Arial", 21.0f, juce::Font::plain));
    g.drawText ("COMPRESSOR", 680 - 210, 10, 192, 30, juce::Justification::right);

    auto faceplate = juce::Rectangle<float> (10.0f, 54.0f, 660.0f, 168.0f);
    g.setGradientFill (juce::ColourGradient (juce::Colour (0xff312822), 10.0f, 54.0f,
                                             juce::Colour (0xff241d18), 10.0f, 222.0f, false));
    g.fillRoundedRectangle (faceplate, 3.0f);
    g.setColour (juce::Colour (0xff4a3e35));
    g.drawRoundedRectangle (faceplate, 3.0f, 1.0f);

    g.setColour (juce::Colour (0xffe8b931));
    g.setFont (juce::Font (13.5f, juce::Font::bold));
    g.drawText ("INPUT", 45, 56, 120, 20, juce::Justification::centred);
    g.drawText ("RELEASE", 185, 56, 120, 20, juce::Justification::centred);
    g.drawText ("DYNAMIC RANGE REDUCTION", 385, 56, 265, 20, juce::Justification::centred);

    drawDialScale (g, { 105.0f, 138.0f }, 52.0f, false);
    drawDialScale (g, { 245.0f, 138.0f }, 52.0f, true);
    drawVuMeter (g, { 385.0f, 78.0f, 265.0f, 94.0f });

    g.setColour (juce::Colour (0xffb89b5e));
    g.setFont (juce::Font (9.0f, juce::Font::bold));
    g.drawText ("OUT", 390, 184, 26, 14, juce::Justification::right);
    g.drawText ("MIX", 476, 184, 26, 14, juce::Justification::right);

    if (inputHudAlpha > 0.02f)
    {
        float normIn = ((float) inputSlider.getValue() - 1.0f) / 9.0f;
        float inDb = -12.0f + std::pow (normIn, 1.15f) * 36.0f;
        juce::String txt = (inDb >= 0.0f ? "+" : "") + juce::String (inDb, 1) + " dB";
        g.setOpacity (inputHudAlpha);
        drawValueReadout (g, { 73.0f, 196.0f, 64.0f, 18.0f }, txt);
        g.setOpacity (1.0f);
    }

    if (releaseHudAlpha > 0.02f)
    {
        float normRel = ((float) releaseSlider.getValue() - 1.0f) / 9.0f;
        float relSec = 0.1f * std::pow (20.0f, normRel);
        juce::String txt = (relSec < 1.0f) ? (juce::String (juce::roundToInt (relSec * 1000.0f)) + " ms")
                                           : (juce::String (relSec, 2) + " s");
        g.setOpacity (releaseHudAlpha);
        drawValueReadout (g, { 213.0f, 196.0f, 64.0f, 18.0f }, txt);
        g.setOpacity (1.0f);
    }

    if (trimHudAlpha > 0.02f)
    {
        juce::String txt = outputSlider.isMouseOverOrDragging()
            ? ((outputSlider.getValue() >= 0.0 ? "+" : "") + juce::String (outputSlider.getValue(), 1) + " dB")
            : (juce::String (juce::roundToInt (mixSlider.getValue())) + " %");
        g.setOpacity (trimHudAlpha);
        drawValueReadout (g, { 425.0f, 152.0f, 68.0f, 17.0f }, txt);
        g.setOpacity (1.0f);
    }
}

void AccessitCompressorAudioProcessorEditor::resized()
{
    const float scale = (float) getWidth() / 680.0f;
    inputSlider.setBounds   (juce::roundToInt (50  * scale), juce::roundToInt (83  * scale), juce::roundToInt (110 * scale), juce::roundToInt (110 * scale));
    releaseSlider.setBounds (juce::roundToInt (190 * scale), juce::roundToInt (83  * scale), juce::roundToInt (110 * scale), juce::roundToInt (110 * scale));
    bypassToggle.setBounds  (juce::roundToInt (318 * scale), juce::roundToInt (92  * scale), juce::roundToInt (54  * scale), juce::roundToInt (68  * scale));
    scHpfToggle.setBounds   (juce::roundToInt (318 * scale), juce::roundToInt (168 * scale), juce::roundToInt (54  * scale), juce::roundToInt (26  * scale));

    outputSlider.setBounds  (juce::roundToInt (418 * scale), juce::roundToInt (176 * scale), juce::roundToInt (32  * scale), juce::roundToInt (32  * scale));
    mixSlider.setBounds     (juce::roundToInt (504 * scale), juce::roundToInt (176 * scale), juce::roundToInt (32  * scale), juce::roundToInt (32  * scale));
    attackButton.setBounds  (juce::roundToInt (564 * scale), juce::roundToInt (180 * scale), juce::roundToInt (86  * scale), juce::roundToInt (24  * scale));
}
