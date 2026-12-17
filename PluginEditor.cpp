#include "PluginEditor.h"

// ==============================================================================
// ESTILO VISUAL QUIRÚRGICO BLANCO PLATEADO (WEISS / KRONOSON TAPE)
// ==============================================================================
void TapeSilverLookAndFeel::drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                                              float sliderPos, const float rotaryStartAngle,
                                              const float rotaryEndAngle, juce::Slider&)
{
    auto bounds = juce::Rectangle<float> ((float) x, (float) y, (float) width, (float) height).reduced (width * 0.11f);
    auto radius = juce::jmin (bounds.getWidth(), bounds.getHeight()) / 2.0f;
    auto centre = bounds.getCentre();
    auto angle  = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);

    g.setColour (juce::Colour (0xff3c4045));
    for (int i = 0; i <= 10; ++i)
    {
        float tickAngle = rotaryStartAngle + (i / 10.0f) * (rotaryEndAngle - rotaryStartAngle);
        auto p1 = centre.getPointOnCircumference (radius * 1.10f, tickAngle);
        auto p2 = centre.getPointOnCircumference (radius * (i % 5 == 0 ? 1.22f : 1.16f), tickAngle);
        g.drawLine (p1.x, p1.y, p2.x, p2.y, (i % 5 == 0) ? 1.4f : 0.9f);
    }

    juce::ColourGradient shadowGrad (juce::Colours::black.withAlpha (0.48f), centre.x + radius * 0.08f, centre.y + radius * 0.16f,
                                     juce::Colours::transparentBlack, centre.x + radius * 1.28f, centre.y + radius * 1.28f, true);
    g.setGradientFill (shadowGrad);
    g.fillEllipse (centre.x - radius * 1.16f, centre.y - radius * 1.10f, radius * 2.38f, radius * 2.38f);

    g.setColour (juce::Colour (0xff16181a));
    g.fillEllipse (centre.x - radius, centre.y - radius, radius * 2.0f, radius * 2.0f);

    g.setColour (juce::Colour (0xff484d54));
    for (int i = 0; i < 36; ++i)
    {
        float fluteAngle = angle + (i * juce::MathConstants<float>::twoPi / 36.0f);
        auto p1 = centre.getPointOnCircumference (radius * 0.88f, fluteAngle);
        auto p2 = centre.getPointOnCircumference (radius * 0.99f, fluteAngle);
        g.drawLine (p1.x, p1.y, p2.x, p2.y, 1.0f);
    }

    g.setColour (juce::Colours::white.withAlpha (0.35f));
    g.drawEllipse (centre.x - radius + 0.8f, centre.y - radius + 0.8f, (radius - 0.8f) * 2.0f, (radius - 0.8f) * 2.0f, 1.1f);

    float innerR = radius * 0.84f;
    juce::ColourGradient faceGrad (juce::Colour (0xff2c3035), centre.x - innerR * 0.6f, centre.y - innerR * 0.6f,
                                   juce::Colour (0xff101214), centre.x + innerR * 0.8f, centre.y + innerR * 0.8f, false);
    g.setGradientFill (faceGrad);
    g.fillEllipse (centre.x - innerR, centre.y - innerR, innerR * 2.0f, innerR * 2.0f);

    {
        juce::Graphics::ScopedSaveState clipState (g);
        juce::Path circleClip;
        circleClip.addEllipse (centre.x - innerR, centre.y - innerR, innerR * 2.0f, innerR * 2.0f);
        g.reduceClipRegion (circleClip);

        juce::Path glassArc;
        glassArc.addEllipse (centre.x - innerR * 1.1f, centre.y - innerR * 1.35f, innerR * 2.2f, innerR * 1.55f);

        juce::ColourGradient glassGrad (juce::Colours::white.withAlpha (0.16f), centre.x, centre.y - innerR,
                                        juce::Colours::white.withAlpha (0.01f), centre.x, centre.y + innerR * 0.1f, false);
        g.setGradientFill (glassGrad);
        g.fillPath (glassArc);
    }

    g.setColour (juce::Colour (0xff090a0b));
    g.drawEllipse (centre.x - innerR, centre.y - innerR, innerR * 2.0f, innerR * 2.0f, 1.0f);

    auto pStart = centre.getPointOnCircumference (innerR * 0.28f, angle);
    auto pEnd   = centre.getPointOnCircumference (innerR * 0.92f, angle);
    g.setColour (juce::Colour (0xfff8fafc));
    g.drawLine (pStart.x, pStart.y, pEnd.x, pEnd.y, juce::jmax (1.8f, radius * 0.08f));
}

void TapeSilverLookAndFeel::drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                                              bool, bool)
{
    auto bounds = button.getLocalBounds().toFloat().reduced (1.5f);
    bool isOn   = button.getToggleState();
    int ledColorType = button.getProperties().getWithDefault ("ledColor", 0);

    juce::Colour activeColor = juce::Colour (0xffff9d00); // Ámbar
    if (ledColorType == 1) activeColor = juce::Colour (0xff00b4ff); // Cian Ampex
    else if (ledColorType == 2) activeColor = juce::Colour (0xffff4522); // Rojo Telefunken
    else if (ledColorType == 3) activeColor = juce::Colour (0xff10b981); // Verde Auto/Speed
    else if (ledColorType == 4) activeColor = juce::Colour (0xffef4444); // Rojo Bypass

    g.setColour (juce::Colour (0xff6e757c).withAlpha (0.55f));
    g.fillRoundedRectangle (bounds.expanded (1.0f), 4.0f);
    g.setColour (juce::Colours::white.withAlpha (0.65f));
    g.drawLine (bounds.getX(), bounds.getBottom() + 1.0f, bounds.getRight(), bounds.getBottom() + 1.0f, 1.0f);

    if (isOn)
    {
        g.setColour (activeColor.withAlpha (0.22f));
        g.fillRoundedRectangle (bounds.expanded (3.0f), 5.0f);
    }

    juce::ColourGradient btnGrad (isOn ? juce::Colour (0xff232629) : juce::Colour (0xfff7f9fa),
                                  bounds.getX(), bounds.getY(),
                                  isOn ? juce::Colour (0xff141618) : juce::Colour (0xffdce1e5),
                                  bounds.getX(), bounds.getBottom(), false);
    g.setGradientFill (btnGrad);
    g.fillRoundedRectangle (bounds, 3.5f);

    g.setColour (isOn ? activeColor.withAlpha (0.90f) : juce::Colour (0xff8c939a));
    g.drawRoundedRectangle (bounds, 3.5f, 1.1f);

    auto ledRect = juce::Rectangle<float> (bounds.getX() + 5.0f, bounds.getCentreY() - 5.0f, 3.0f, 10.0f);
    if (isOn)
    {
        g.setColour (activeColor.withAlpha (0.45f));
        g.fillRoundedRectangle (ledRect.expanded (2.2f), 2.0f);
        g.setColour (activeColor);
        g.fillRoundedRectangle (ledRect, 1.5f);
    }
    else
    {
        g.setColour (juce::Colour (0xffa6acb2));
        g.fillRoundedRectangle (ledRect, 1.5f);
    }

    juce::Font font (juce::FontOptions ("Bahnschrift", bounds.getHeight() * 0.43f, juce::Font::bold));
    font.setExtraKerningFactor (0.04f);
    g.setFont (font);

    g.setColour (isOn ? juce::Colour (0xfff4f6f8) : juce::Colour (0xff202428));
    g.drawText (button.getButtonText(), (int) (bounds.getX() + 12.0f), (int) bounds.getY(),
                (int) (bounds.getWidth() - 14.0f), (int) bounds.getHeight(), juce::Justification::centredLeft, false);
}

// ==============================================================================
// EDITOR PRINCIPAL: KRONOSON TAPE (PUENTE DE CABEZALES MAGNÉTICOS EN VIVO)
// ==============================================================================
KronosonTapeAudioProcessorEditor::KronosonTapeAudioProcessorEditor (KronosonTapeAudioProcessor& p)
    : AudioProcessorEditor (&p), audioProcessor (p)
{
    setLookAndFeel (&silverLookAndFeel);

    // 1. Grupo 101: Perfiles de Máquina de Cinta
    auto setupMachineBtn = [this](juce::ToggleButton& btn, int idx, int colorCode)
    {
        btn.setRadioGroupId (101);
        btn.getProperties().set ("ledColor", colorCode);
        btn.onClick = [this, idx]
        {
            if (auto* param = audioProcessor.apvts.getParameter ("MACHINE"))
                param->setValueNotifyingHost (idx / 2.0f);
        };
        addAndMakeVisible (btn);
    };

    setupMachineBtn (swissBtn,  0, 0);
    setupMachineBtn (masterBtn, 1, 1);
    setupMachineBtn (germanBtn, 2, 2);

    // 2. Grupo 102: Velocidad (15 IPS vs 30 IPS)
    speed15Btn.setRadioGroupId (102);
    speed30Btn.setRadioGroupId (102);
    speed15Btn.getProperties().set ("ledColor", 0);
    speed30Btn.getProperties().set ("ledColor", 3);
    speed15Btn.onClick = [this] { if (auto* pm = audioProcessor.apvts.getParameter ("SPEED")) pm->setValueNotifyingHost (0.0f); };
    speed30Btn.onClick = [this] { if (auto* pm = audioProcessor.apvts.getParameter ("SPEED")) pm->setValueNotifyingHost (1.0f); };
    addAndMakeVisible (speed15Btn);
    addAndMakeVisible (speed30Btn);

    // 3. Grupo 103: Norma EQ (NAB vs CCIR)
    nabBtn.setRadioGroupId (103);
    ccirBtn.setRadioGroupId (103);
    nabBtn.getProperties().set ("ledColor", 1);
    ccirBtn.getProperties().set ("ledColor", 2);
    nabBtn.onClick  = [this] { if (auto* pm = audioProcessor.apvts.getParameter ("EQ_STD")) pm->setValueNotifyingHost (0.0f); };
    ccirBtn.onClick = [this] { if (auto* pm = audioProcessor.apvts.getParameter ("EQ_STD")) pm->setValueNotifyingHost (1.0f); };
    addAndMakeVisible (nabBtn);
    addAndMakeVisible (ccirBtn);

    // 4. Perillas
    auto initKnob = [this](juce::Slider& s)
    {
        s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        addAndMakeVisible (s);
    };

    initKnob (fluxSlider);
    initKnob (headBumpSlider);
    initKnob (flutterSlider);
    initKnob (outputSlider);

    autoGainBtn.getProperties().set ("ledColor", 3);
    bypassBtn.getProperties().set ("ledColor", 4);
    addAndMakeVisible (autoGainBtn);
    addAndMakeVisible (bypassBtn);

    // 5. Navegador de Presets
    auto styleTopBtn = [this](juce::TextButton& b)
    {
        b.setColour (juce::TextButton::buttonColourId, juce::Colour (0xffe6e9ec));
        b.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffcfd4d9));
        b.setColour (juce::TextButton::textColourOffId, juce::Colour (0xff1c2024));
        addAndMakeVisible (b);
    };

    styleTopBtn (prevPresetBtn);
    styleTopBtn (nextPresetBtn);
    styleTopBtn (presetMenuBtn);

    presetMenuBtn.setButtonText (audioProcessor.getPresets()[audioProcessor.getCurrentProgram()].name);
    presetMenuBtn.onClick = [this] { showPresetMenu(); };

    prevPresetBtn.onClick = [this]
    {
        int total = audioProcessor.getNumPrograms();
        int next  = (audioProcessor.getCurrentProgram() - 1 + total) % total;
        audioProcessor.loadPreset (next);
        presetMenuBtn.setButtonText (audioProcessor.getPresets()[next].name);
    };

    nextPresetBtn.onClick = [this]
    {
        int total = audioProcessor.getNumPrograms();
        int next  = (audioProcessor.getCurrentProgram() + 1) % total;
        audioProcessor.loadPreset (next);
        presetMenuBtn.setButtonText (audioProcessor.getPresets()[next].name);
    };

    fluxAtt     = std::make_unique<SliderAttachment> (audioProcessor.apvts, "FLUX", fluxSlider);
    headBumpAtt = std::make_unique<SliderAttachment> (audioProcessor.apvts, "HEAD_BUMP", headBumpSlider);
    flutterAtt  = std::make_unique<SliderAttachment> (audioProcessor.apvts, "FLUTTER", flutterSlider);
    outputAtt   = std::make_unique<SliderAttachment> (audioProcessor.apvts, "OUTPUT", outputSlider);

    autoGainAtt = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "AUTO_GAIN", autoGainBtn);
    bypassAtt   = std::make_unique<ButtonAttachment> (audioProcessor.apvts, "BYPASS", bypassBtn);

    setResizable (true, true);
    setResizeLimits (600, 260, 1480, 640);
    getConstrainer()->setFixedAspectRatio (740.0 / 320.0);

    setSize (740, 320);
    startTimerHz (60);
}

KronosonTapeAudioProcessorEditor::~KronosonTapeAudioProcessorEditor()
{
    stopTimer();
    setLookAndFeel (nullptr);
}

void KronosonTapeAudioProcessorEditor::showPresetMenu()
{
    juce::PopupMenu mainMenu;
    const auto& allPresets = audioProcessor.getPresets();

    juce::StringArray categories;
    for (const auto& p : allPresets)
        categories.addIfNotAlreadyThere (p.category);

    for (const auto& cat : categories)
    {
        juce::PopupMenu subMenu;
        for (int i = 0; i < (int) allPresets.size(); ++i)
        {
            if (allPresets[i].category == cat)
            {
                bool isCurrent = (i == audioProcessor.getCurrentProgram());
                subMenu.addItem (i + 1, allPresets[i].name, true, isCurrent);
            }
        }
        mainMenu.addSubMenu (cat, subMenu);
    }

    mainMenu.showMenuAsync (juce::PopupMenu::Options().withTargetComponent (&presetMenuBtn),
                            [this, &allPresets](int result)
                            {
                                if (result > 0)
                                {
                                    int idx = result - 1;
                                    audioProcessor.loadPreset (idx);
                                    presetMenuBtn.setButtonText (allPresets[idx].name);
                                }
                            });
}

void KronosonTapeAudioProcessorEditor::timerCallback()
{
    int mIdx = static_cast<int> (*audioProcessor.apvts.getRawParameterValue ("MACHINE"));
    if (mIdx == 0 && !swissBtn.getToggleState())  swissBtn.setToggleState (true, juce::dontSendNotification);
    if (mIdx == 1 && !masterBtn.getToggleState()) masterBtn.setToggleState (true, juce::dontSendNotification);
    if (mIdx == 2 && !germanBtn.getToggleState()) germanBtn.setToggleState (true, juce::dontSendNotification);

    int sIdx = static_cast<int> (*audioProcessor.apvts.getRawParameterValue ("SPEED"));
    if (sIdx == 0 && !speed15Btn.getToggleState()) speed15Btn.setToggleState (true, juce::dontSendNotification);
    if (sIdx == 1 && !speed30Btn.getToggleState()) speed30Btn.setToggleState (true, juce::dontSendNotification);

    int eIdx = static_cast<int> (*audioProcessor.apvts.getRawParameterValue ("EQ_STD"));
    if (eIdx == 0 && !nabBtn.getToggleState())  nabBtn.setToggleState (true, juce::dontSendNotification);
    if (eIdx == 1 && !ccirBtn.getToggleState()) ccirBtn.setToggleState (true, juce::dontSendNotification);

    auto smoothMeter = [](float current, float target)
    {
        float coeff = (target > current) ? 0.45f : 0.16f;
        return current + (target - current) * coeff;
    };

    smoothIn   = smoothMeter (smoothIn,   audioProcessor.inputDb.load());
    smoothOut  = smoothMeter (smoothOut,  audioProcessor.outputDb.load());
    smoothFlux = smoothMeter (smoothFlux, audioProcessor.magneticFlux.load());

    // Velocidad visual real de avance de la cinta (15 IPS vs 30 IPS)
    bool isBypassed = *audioProcessor.apvts.getRawParameterValue ("BYPASS") > 0.5f;
    if (!isBypassed)
    {
        float scrollSpeed = (sIdx == 0) ? 1.8f : 3.6f;
        tapeScrollPhase += scrollSpeed;
        if (tapeScrollPhase > 24.0f) tapeScrollPhase -= 24.0f;

        rollerAngle += (sIdx == 0) ? 0.08f : 0.16f;
        if (rollerAngle > juce::MathConstants<float>::twoPi)
            rollerAngle -= juce::MathConstants<float>::twoPi;
    }

    repaint();
}

void KronosonTapeAudioProcessorEditor::generateSilverTexture (int w, int h)
{
    if (w <= 0 || h <= 0) return;

    cachedSilverPanel = juce::Image (juce::Image::RGB, w, h, true);
    juce::Graphics g (cachedSilverPanel);
    juce::Random rng (202603);

    float scale = w / 740.0f;

    juce::ColourGradient silverGrad (juce::Colour (0xfff4f6f7), 0.0f, 0.0f,
                                     juce::Colour (0xffd6dce0), (float) w, (float) h, false);
    g.setGradientFill (silverGrad);
    g.fillAll();

    for (int y = 0; y < h; ++y)
    {
        float alpha = rng.nextFloat() * 0.030f;
        g.setColour ((rng.nextBool() ? juce::Colours::white : juce::Colour (0xff8a929a)).withAlpha (alpha));
        g.drawHorizontalLine (y, 0.0f, (float) w);
    }

    g.setColour (juce::Colour (0xff7c838a));
    g.drawRect (0, 0, w, h, (int) juce::jmax (1.0f, 1.5f * scale));

    float earW = 24.0f * scale;
    g.setColour (juce::Colour (0xffccd2d7));
    g.fillRect (1.0f, 1.0f, earW, (float) h - 2.0f);
    g.fillRect ((float) w - earW - 1.0f, 1.0f, earW, (float) h - 2.0f);

    auto drawEngravedVLine = [&](float x, float y1, float y2)
    {
        g.setColour (juce::Colour (0xff969ea6));
        g.drawLine (x, y1, x, y2, 1.0f * scale);
        g.setColour (juce::Colours::white.withAlpha (0.70f));
        g.drawLine (x + 1.0f * scale, y1, x + 1.0f * scale, y2, 1.0f * scale);
    };

    auto drawEngravedHLine = [&](float x1, float x2, float y)
    {
        g.setColour (juce::Colour (0xff969ea6));
        g.drawLine (x1, y, x2, y, 1.0f * scale);
        g.setColour (juce::Colours::white.withAlpha (0.70f));
        g.drawLine (x1, y + 1.0f * scale, x2, y + 1.0f * scale, 1.0f * scale);
    };

    drawEngravedVLine (earW, 0.0f, (float) h);
    drawEngravedVLine ((float) w - earW, 0.0f, (float) h);

    auto drawAllenScrew = [&](float cx, float cy)
    {
        float r = 4.6f * scale;
        g.setColour (juce::Colour (0xff525860));
        g.fillEllipse (cx - r, cy - r, r * 2.0f, r * 2.0f);
        juce::ColourGradient screwGrad (juce::Colour (0xffe8ecef), cx - r * 0.5f, cy - r * 0.5f,
                                        juce::Colour (0xff8c949c), cx + r * 0.6f, cy + r * 0.6f, false);
        g.setGradientFill (screwGrad);
        g.fillEllipse (cx - r * 0.85f, cy - r * 0.85f, r * 1.7f, r * 1.7f);
        g.setColour (juce::Colour (0xff2c3035));
        g.fillEllipse (cx - r * 0.38f, cy - r * 0.38f, r * 0.76f, r * 0.76f);
    };

    drawAllenScrew (earW * 0.5f, 26.0f * scale);
    drawAllenScrew (earW * 0.5f, (float) h - 26.0f * scale);
    drawAllenScrew ((float) w - earW * 0.5f, 26.0f * scale);
    drawAllenScrew ((float) w - earW * 0.5f, (float) h - 26.0f * scale);

    float headerH = 44.0f * scale;
    float midDivY = 186.0f * scale;
    drawEngravedHLine (earW, (float) w - earW, headerH);
    drawEngravedHLine (earW, (float) w - earW, midDivY);
    drawEngravedVLine (186.0f * scale, headerH, midDivY);

    // FIRMA CALIGRÁFICA "Kronoson"
    juce::Font sigFont (juce::FontOptions ("Segoe Script", 21.0f * scale, juce::Font::bold));
    sigFont.setExtraKerningFactor (-0.02f);
    g.setFont (sigFont);

    g.setColour (juce::Colours::white.withAlpha (0.80f));
    g.drawText ("Kronoson", (int) (36.0f * scale), (int) (8.0f * scale) + 1, (int) (135.0f * scale), (int) (28.0f * scale), juce::Justification::left);
    g.setColour (juce::Colour (0xff15181b));
    g.drawText ("Kronoson", (int) (36.0f * scale), (int) (8.0f * scale), (int) (135.0f * scale), (int) (28.0f * scale), juce::Justification::left);

    juce::Font subFont (juce::FontOptions ("Bahnschrift", 11.0f * scale, juce::Font::bold));
    subFont.setExtraKerningFactor (0.14f);
    g.setFont (subFont);
    g.setColour (juce::Colour (0xff4a5058));
    g.drawText ("ANALOG TAPE RECORDER", (int) (164.0f * scale), (int) (15.0f * scale), (int) (190.0f * scale), (int) (16.0f * scale), juce::Justification::left);

    juce::Font secFont (juce::FontOptions ("Bahnschrift", 9.0f * scale, juce::Font::bold));
    secFont.setExtraKerningFactor (0.12f);
    g.setFont (secFont);
    g.setColour (juce::Colour (0xff5c636b));
    g.drawText ("TAPE FORMULA",     (int) (28.0f * scale),  (int) (48.0f * scale), (int) (154.0f * scale), (int) (13.0f * scale), juce::Justification::centred);
    g.drawText ("TAPE HEAD BRIDGE", (int) (192.0f * scale), (int) (48.0f * scale), (int) (516.0f * scale), (int) (13.0f * scale), juce::Justification::centred);
}

void KronosonTapeAudioProcessorEditor::paint (juce::Graphics& g)
{
    if (cachedSilverPanel.isNull() || cachedSilverPanel.getWidth() != getWidth() || cachedSilverPanel.getHeight() != getHeight())
        generateSilverTexture (getWidth(), getHeight());

    g.drawImageAt (cachedSilverPanel, 0, 0);

    float scale = getWidth() / 740.0f;
    bool isBypassed = *audioProcessor.apvts.getRawParameterValue ("BYPASS") > 0.5f;
    float flutterVal = (float) flutterSlider.getValue();

    // ==========================================================================
    // PUENTE DE CABEZALES MAGNÉTICOS EN VIVO (INNOVACIÓN SIN CARRETES GIRANDO)
    // ==========================================================================
    auto bridgeBox = juce::Rectangle<float> (198.0f * scale, 64.0f * scale, 504.0f * scale, 112.0f * scale);
    g.setColour (juce::Colour (0xff15181b));
    g.fillRoundedRectangle (bridgeBox, 5.0f * scale);
    g.setColour (juce::Colour (0xff7e868e));
    g.drawRoundedRectangle (bridgeBox, 5.0f * scale, 1.3f * scale);

    {
        juce::Graphics::ScopedSaveState clipState (g);
        g.reduceClipRegion (bridgeBox.reduced (2.0f * scale).toNearestInt());

        // Cuadrícula sutil de osciloscopio de laboratorio en el fondo del visor
        g.setColour (juce::Colour (0xff22272c));
        for (float gx = bridgeBox.getX() + 24.0f * scale; gx < bridgeBox.getRight(); gx += 24.0f * scale)
            g.drawVerticalLine ((int) gx, bridgeBox.getY(), bridgeBox.getBottom());
        g.drawHorizontalLine ((int) bridgeBox.getCentreY(), bridgeBox.getX(), bridgeBox.getRight());

        // Vibración vertical sutil de la cinta proporcional al Flutter y al flujo magnético
        float vibY = (!isBypassed && smoothFlux > 0.05f)
                   ? (std::sin (rollerAngle * 6.0f) * flutterVal * 2.5f * scale)
                   : 0.0f;
        float tapeY = bridgeBox.getCentreY() + 12.0f * scale + vibY;

        // 1. La cinta magnética de óxido marrón cruzando horizontalmente
        float tapeH = 14.0f * scale;
        juce::ColourGradient tapeGrad (juce::Colour (0xff4a2511), bridgeBox.getX(), tapeY - tapeH * 0.5f,
                                       juce::Colour (0xff2b1408), bridgeBox.getX(), tapeY + tapeH * 0.5f, false);
        g.setGradientFill (tapeGrad);
        g.fillRect (bridgeBox.getX(), tapeY - tapeH * 0.5f, bridgeBox.getWidth(), tapeH);

        // Partículas/ondas de flujo magnético viajando sobre la cinta según la velocidad (15 / 30 IPS)
        if (!isBypassed && smoothFlux > 0.02f)
        {
            juce::Colour fluxCol = (smoothFlux > 0.72f) ? juce::Colour (0xffef4444)
                                 : (smoothFlux > 0.35f) ? juce::Colour (0xfff59e0b)
                                                        : juce::Colour (0xff0ea5e9);

            g.setColour (fluxCol.withAlpha (0.25f + smoothFlux * 0.65f));
            float step = 24.0f * scale;
            for (float wx = bridgeBox.getX() - step + tapeScrollPhase * scale; wx < bridgeBox.getRight(); wx += step)
            {
                float waveH = tapeH * (0.3f + smoothFlux * 0.65f);
                g.fillRoundedRectangle (wx, tapeY - waveH * 0.5f, 6.0f * scale, waveH, 2.0f);
            }
        }

        // 2. Rodillos guía metálicos izquierdo y derecho (girando con rollerAngle)
        auto drawGuideRoller = [&](float cx, float cy)
        {
            float r = 16.0f * scale;
            g.setColour (juce::Colours::black.withAlpha (0.5f));
            g.fillEllipse (cx - r + 2.0f, cy - r + 2.0f, r * 2.0f, r * 2.0f);

            juce::ColourGradient metalGrad (juce::Colour (0xffd6dce2), cx - r, cy - r,
                                            juce::Colour (0xff6c747c), cx + r, cy + r, false);
            g.setGradientFill (metalGrad);
            g.fillEllipse (cx - r, cy - r, r * 2.0f, r * 2.0f);

            g.setColour (juce::Colour (0xff25292e));
            g.fillEllipse (cx - r * 0.45f, cy - r * 0.45f, r * 0.9f, r * 0.9f);

            // Marca de rotación en el rodillo
            auto p1 = juce::Point<float> (cx, cy).getPointOnCircumference (r * 0.5f, rollerAngle);
            auto p2 = juce::Point<float> (cx, cy).getPointOnCircumference (r * 0.9f, rollerAngle);
            g.setColour (juce::Colour (0xff1a1d21));
            g.drawLine (p1.x, p1.y, p2.x, p2.y, 1.8f * scale);
        };

        drawGuideRoller (234.0f * scale, tapeY - 12.0f * scale);
        drawGuideRoller (666.0f * scale, tapeY - 12.0f * scale);

        // 3. Bloque Central de 3 Cabezales Magnéticos (ERASE | RECORD | REPRODUCE)
        auto drawMagHead = [&](float cx, const juce::String& label, bool isActiveHead)
        {
            float hw = 54.0f * scale;
            float hh = 42.0f * scale;
            auto headRect = juce::Rectangle<float> (cx - hw * 0.5f, tapeY - hh - 2.0f * scale, hw, hh);

            juce::ColourGradient headGrad (juce::Colour (0xffb8c0c8), headRect.getX(), headRect.getY(),
                                           juce::Colour (0xff5c646c), headRect.getRight(), headRect.getBottom(), false);
            g.setGradientFill (headGrad);
            g.fillRoundedRectangle (headRect, 4.0f * scale);

            g.setColour (juce::Colour (0xff22262a));
            g.drawRoundedRectangle (headRect, 4.0f * scale, 1.2f * scale);

            // Entrehierro magnético vertical en el centro del cabezal (brilla con el flujo)
            g.setColour (isActiveHead && !isBypassed
                         ? juce::Colour (0xfff59e0b).withAlpha (0.4f + smoothFlux * 0.6f)
                         : juce::Colour (0xff1c2024));
            g.fillRect (cx - 1.2f * scale, headRect.getY() + 6.0f * scale, 2.4f * scale, hh - 8.0f * scale);

            g.setColour (juce::Colour (0xff14171a));
            g.setFont (juce::FontOptions ("Bahnschrift", 8.5f * scale, juce::Font::bold));
            g.drawText (label, headRect.toNearestInt(), juce::Justification::centred, false);
        };

        drawMagHead (340.0f * scale, "ERASE",     false);
        drawMagHead (450.0f * scale, "RECORD",    true);
        drawMagHead (560.0f * scale, "REPRODUCE", true);

        // 4. Lectura técnica de flujo magnético en nWb/m dentro del visor arriba a la derecha
        float fluxKnob = (float) fluxSlider.getValue();
        int nwbVal = (int) juce::jmap (fluxKnob, 185.0f, 1040.0f);
        g.setColour (juce::Colour (0xff9ca3af));
        g.setFont (juce::FontOptions ("Bahnschrift", 9.0f * scale, juce::Font::bold));
        g.drawText ("REF FLUX: " + juce::String (nwbVal) + " nWb/m",
                    (int) (540.0f * scale), (int) (68.0f * scale), (int) (152.0f * scale), (int) (14.0f * scale),
                    juce::Justification::right, false);
    }

    // ==========================================================================
    // SECCIÓN INFERIOR: MEDIDORES LED + SELECTORES DE CINTA + 4 PERILLAS
    // ==========================================================================
    auto meterBox = juce::Rectangle<float> (36.0f * scale, 200.0f * scale, 74.0f * scale, 104.0f * scale);
    g.setColour (juce::Colour (0xff16191c));
    g.fillRoundedRectangle (meterBox, 4.0f * scale);
    g.setColour (juce::Colour (0xff7e868e));
    g.drawRoundedRectangle (meterBox, 4.0f * scale, 1.2f * scale);

    g.setColour (juce::Colour (0xffd0d6dc));
    g.setFont (juce::FontOptions ("Bahnschrift", 8.5f * scale, juce::Font::bold));
    g.drawText ("IN",  (int) (40.0f * scale), (int) (203.0f * scale), (int) (26.0f * scale), (int) (11.0f * scale), juce::Justification::centred, false);
    g.drawText ("OUT", (int) (78.0f * scale), (int) (203.0f * scale), (int) (26.0f * scale), (int) (11.0f * scale), juce::Justification::centred, false);

    auto drawBar = [&](float x, float y, float w, float h, float dbVal)
    {
        g.setColour (juce::Colour (0xff0b0d0f));
        g.fillRoundedRectangle (x, y, w, h, 1.5f);

        float norm = juce::jlimit (0.0f, 1.0f, juce::jmap (dbVal, -48.0f, 0.0f, 0.0f, 1.0f));
        float fillH = h * norm;
        if (fillH > 1.0f)
        {
            juce::Colour barColor = (dbVal > -3.0f)  ? juce::Colour (0xffef4444)
                                  : (dbVal > -12.0f) ? juce::Colour (0xfff59e0b)
                                                     : juce::Colour (0xff0ea5e9);
            g.setColour (barColor);
            g.fillRoundedRectangle (x + 1.0f, y + h - fillH, w - 2.0f, fillH, 1.0f);
        }
    };

    drawBar (48.0f * scale, 217.0f * scale, 10.0f * scale, 78.0f * scale, smoothIn);
    drawBar (86.0f * scale, 217.0f * scale, 10.0f * scale, 78.0f * scale, smoothOut);

    // Etiquetas dinámicas de las 4 perillas
    auto drawKnobLabel = [&](juce::Slider& s, const juce::String& title, const juce::String& activeVal, int cx)
    {
        bool isDragging = s.isMouseOverOrDragging();
        juce::Font lblFont (juce::FontOptions ("Bahnschrift", 10.0f * scale, juce::Font::bold));
        lblFont.setExtraKerningFactor (0.08f);
        g.setFont (lblFont);

        g.setColour (isDragging ? juce::Colour (0xff0284c7) : juce::Colour (0xff202428));
        g.drawText (isDragging ? activeVal : title,
                    (int) (cx - 42.0f * scale), (int) (274.0f * scale), (int) (84.0f * scale), (int) (15.0f * scale),
                    juce::Justification::centred, false);
    };

    float fluxVal    = (float) fluxSlider.getValue();
    float bumpVal    = (float) headBumpSlider.getValue();
    float fltVal     = (float) flutterSlider.getValue();
    float outVal     = (float) outputSlider.getValue();

    juce::String fluxStr = "+" + juce::String (fluxVal * 9.0f, 1) + " VU";
    juce::String bumpStr = "+" + juce::String (bumpVal * 6.0f, 1) + " dB";
    juce::String fltStr  = juce::String (fltVal * 0.25f, 2) + "%";
    float outDb          = juce::Decibels::gainToDecibels (outVal, -60.0f);
    juce::String outStr  = (outVal <= 0.001f) ? "-INF dB" : ((outDb >= 0.0f ? "+" : "") + juce::String (outDb, 1) + " dB");

    drawKnobLabel (fluxSlider,     "FLUX",      fluxStr, (int) (316.0f * scale));
    drawKnobLabel (headBumpSlider, "HEAD BUMP", bumpStr, (int) (398.0f * scale));
    drawKnobLabel (flutterSlider,  "FLUTTER",   fltStr,  (int) (480.0f * scale));
    drawKnobLabel (outputSlider,   "OUTPUT",    outStr,  (int) (562.0f * scale));
}

void KronosonTapeAudioProcessorEditor::resized()
{
    float scale = getWidth() / 740.0f;

    // 1. Navegador de Presets arriba a la derecha
    int topY = (int) (11.0f * scale);
    int topH = (int) (22.0f * scale);
    prevPresetBtn.setBounds ((int) (420.0f * scale), topY, (int) (24.0f * scale), topH);
    presetMenuBtn.setBounds ((int) (446.0f * scale), topY, (int) (234.0f * scale), topH);
    nextPresetBtn.setBounds ((int) (682.0f * scale), topY, (int) (24.0f * scale), topH);

    // 2. 3 Perfiles de Máquina de Cinta en la columna izquierda
    int machX = (int) (36.0f * scale);
    int machW = (int) (138.0f * scale);
    int machH = (int) (32.0f * scale);
    swissBtn.setBounds  (machX, (int) (66.0f * scale),  machW, machH);
    masterBtn.setBounds (machX, (int) (104.0f * scale), machW, machH);
    germanBtn.setBounds (machX, (int) (142.0f * scale), machW, machH);

    // 3. Selectores de Velocidad (15/30 IPS) y Norma EQ (NAB/CCIR) junto al medidor
    int selW = (int) (68.0f * scale);
    int selH = (int) (28.0f * scale);
    speed15Btn.setBounds ((int) (122.0f * scale), (int) (204.0f * scale), selW, selH);
    speed30Btn.setBounds ((int) (194.0f * scale), (int) (204.0f * scale), selW, selH);
    nabBtn.setBounds     ((int) (122.0f * scale), (int) (240.0f * scale), selW, selH);
    ccirBtn.setBounds    ((int) (194.0f * scale), (int) (240.0f * scale), selW, selH);

    // 4. 4 Perillas estilo Weiss en el bloque inferior central
    int knobSize = (int) (68.0f * scale);
    int knobY    = (int) (200.0f * scale);
    fluxSlider.setBounds     ((int) (282.0f * scale), knobY, knobSize, knobSize);
    headBumpSlider.setBounds ((int) (364.0f * scale), knobY, knobSize, knobSize);
    flutterSlider.setBounds  ((int) (446.0f * scale), knobY, knobSize, knobSize);
    outputSlider.setBounds   ((int) (528.0f * scale), knobY, knobSize, knobSize);

    // 5. Botones de utilidad a la derecha
    int utilX = (int) (612.0f * scale);
    int utilW = (int) (94.0f * scale);
    int utilH = (int) (32.0f * scale);
    autoGainBtn.setBounds (utilX, (int) (206.0f * scale), utilW, utilH);
    bypassBtn.setBounds   (utilX, (int) (246.0f * scale), utilW, utilH);
}
