#pragma once
#include "PluginProcessor.h"

class TapeSilverLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider (juce::Graphics& g, int x, int y, int width, int height,
                           float sliderPos, const float rotaryStartAngle,
                           const float rotaryEndAngle, juce::Slider& slider) override;

    void drawToggleButton (juce::Graphics& g, juce::ToggleButton& button,
                           bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override;
};

class KronosonTapeAudioProcessorEditor : public juce::AudioProcessorEditor,
                                         private juce::Timer
{
public:
    KronosonTapeAudioProcessorEditor (KronosonTapeAudioProcessor&);
    ~KronosonTapeAudioProcessorEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void generateSilverTexture (int width, int height);
    void showPresetMenu();

    KronosonTapeAudioProcessor& audioProcessor;
    TapeSilverLookAndFeel silverLookAndFeel;
    juce::Image cachedSilverPanel;

    float smoothIn   = -60.0f;
    float smoothOut  = -60.0f;
    float smoothFlux = 0.0f;
    float tapeScrollPhase = 0.0f;
    float rollerAngle     = 0.0f;

    // Navegador de Presets por Categorías
    juce::TextButton prevPresetBtn { "<" };
    juce::TextButton nextPresetBtn { ">" };
    juce::TextButton presetMenuBtn { "01. 30 IPS Transparent Master" };

    // 3 Perfiles de Cinta (Studer / Ampex / Telefunken)
    juce::ToggleButton swissBtn   { "SWISS 24-TRK" };
    juce::ToggleButton masterBtn  { "MASTER 1/2\"" };
    juce::ToggleButton germanBtn  { "GERMAN M15" };

    // Selectores de Velocidad y Norma EQ
    juce::ToggleButton speed15Btn { "15 IPS" };
    juce::ToggleButton speed30Btn { "30 IPS" };
    juce::ToggleButton nabBtn     { "NAB" };
    juce::ToggleButton ccirBtn    { "CCIR" };

    // 4 Perillas estilo Weiss con reflejo de cristal
    juce::Slider fluxSlider;
    juce::Slider headBumpSlider;
    juce::Slider flutterSlider;
    juce::Slider outputSlider;

    // Botones de utilidad
    juce::ToggleButton autoGainBtn { "AUTO-GAIN" };
    juce::ToggleButton bypassBtn   { "BYPASS" };

    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAttachment> fluxAtt, headBumpAtt, flutterAtt, outputAtt;
    std::unique_ptr<ButtonAttachment> autoGainAtt, bypassAtt;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KronosonTapeAudioProcessorEditor)
};
