#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

struct TapePreset
{
    juce::String category;
    juce::String name;
    int machine;      // 0 = SWISS 24-TRK (Studer), 1 = MASTER 1/2" (Ampex), 2 = GERMAN M15 (Telefunken)
    int speed;        // 0 = 15 IPS, 1 = 30 IPS
    int eqStandard;   // 0 = NAB (USA), 1 = CCIR (EUR)
    float flux;       // 0.0 .. 1.0 (Saturación magnética)
    float headBump;   // 0.0 .. 1.0 (Resonancia en subgraves)
    float flutter;    // 0.0 .. 1.0 (Wow & Flutter mecánico)
    float output;     // 0.0 .. 1.5
    bool autoGain;
};

class KronosonTapeAudioProcessor : public juce::AudioProcessor
{
public:
    KronosonTapeAudioProcessor();
    ~KronosonTapeAudioProcessor() override = default;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override {}
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return "Kronoson Tape"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return (int) presets.size(); }
    int getCurrentProgram() override { return currentPresetIndex; }
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int, const juce::String&) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    const std::vector<TapePreset>& getPresets() const { return presets; }
    void loadPreset (int index);

    // Lecturas en tiempo real para animar el Puente de Cabezales y medidores LED
    std::atomic<float> inputDb      { -60.0f };
    std::atomic<float> outputDb     { -60.0f };
    std::atomic<float> magneticFlux { 0.0f };

    juce::AudioProcessorValueTreeState apvts;

private:
    juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
    void initPresets();

    std::vector<TapePreset> presets;
    int currentPresetIndex = 0;

    // Filtros físicos de Head Bump, curvas NAB/CCIR y pre-énfasis de grabación/reproducción
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> headBumpFilter;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> airRollOffFilter;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> preEmphasisFilter;
    juce::dsp::ProcessorDuplicator<juce::dsp::IIR::Filter<float>, juce::dsp::IIR::Coefficients<float>> deEmphasisFilter;

    // Línea de retardo fraccionaria para Wow & Flutter mecánico real
    juce::dsp::DelayLine<float, juce::dsp::DelayLineInterpolationTypes::Lagrange3rd> flutterDelay { 2048 };
    float wowPhase     = 0.0f;
    float flutterPhase = 0.0f;

    // Memoria de histéresis magnética por canal
    float prevSampleL = 0.0f;
    float prevSampleR = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (KronosonTapeAudioProcessor)
};
