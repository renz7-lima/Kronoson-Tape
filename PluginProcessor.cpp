#include "PluginProcessor.h"
#include "PluginEditor.h"

KronosonTapeAudioProcessor::KronosonTapeAudioProcessor()
    : AudioProcessor (BusesProperties()
                     .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                     .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "Parameters", createParameterLayout())
{
    initPresets();
}

void KronosonTapeAudioProcessor::initPresets()
{
    presets = {
        // --- MASTERING ---
        { "MASTERING",   "01. 30 IPS Transparent Master", 1, 1, 0, 0.30f, 0.25f, 0.08f, 1.00f, true },
        { "MASTERING",   "02. German CCIR Mastering",     2, 1, 1, 0.40f, 0.35f, 0.06f, 1.00f, true },
        { "MASTERING",   "03. 15 IPS Warm Glue Master",   0, 0, 0, 0.45f, 0.45f, 0.12f, 1.00f, true },

        // --- 808 & BASS ---
        { "808 & BASS",  "04. Swiss 15 IPS 808 Punch",    0, 0, 0, 0.70f, 0.75f, 0.05f, 1.00f, true },
        { "808 & BASS",  "05. Vacodur Sub Saturation",    2, 0, 1, 0.65f, 0.60f, 0.05f, 1.00f, true },

        // --- DRUMS ---
        { "DRUMS",       "06. Boom Bap 24-Track Smash",   0, 0, 0, 0.80f, 0.65f, 0.15f, 1.00f, true },
        { "DRUMS",       "07. Crisp Trap Tape Transient", 1, 1, 0, 0.55f, 0.40f, 0.08f, 1.00f, true },

        // --- VOCALS & R&B ---
        { "VOCALS/R&B",  "08. Silky R&B Vocal Tape",      1, 1, 1, 0.50f, 0.30f, 0.14f, 1.00f, true },
        { "VOCALS/R&B",  "09. Rap Vocal Thickener",       2, 0, 1, 0.60f, 0.45f, 0.10f, 1.00f, true },

        // --- LO-FI / KEYS ---
        { "LO-FI/KEYS",  "10. Dusty Keys & Flutter",      0, 0, 0, 0.65f, 0.55f, 0.65f, 1.00f, true }
    };
}

void KronosonTapeAudioProcessor::loadPreset (int index)
{
    if (index < 0 || index >= (int) presets.size())
        return;

    currentPresetIndex = index;
    const auto& p = presets[index];

    auto setParam = [this](const juce::String& id, float normVal)
    {
        if (auto* param = apvts.getParameter (id))
            param->setValueNotifyingHost (normVal);
    };

    setParam ("MACHINE",   p.machine / 2.0f);
    setParam ("SPEED",     (float) p.speed);
    setParam ("EQ_STD",    (float) p.eqStandard);
    setParam ("FLUX",      p.flux);
    setParam ("HEAD_BUMP", p.headBump);
    setParam ("FLUTTER",   p.flutter);
    setParam ("OUTPUT",    p.output / 1.5f);
    setParam ("AUTO_GAIN", p.autoGain ? 1.0f : 0.0f);
    setParam ("BYPASS",    0.0f);
}

void KronosonTapeAudioProcessor::setCurrentProgram (int index) { loadPreset (index); }
const juce::String KronosonTapeAudioProcessor::getProgramName (int index)
{
    if (index >= 0 && index < (int) presets.size())
        return presets[index].category + " - " + presets[index].name;
    return {};
}

juce::AudioProcessorValueTreeState::ParameterLayout KronosonTapeAudioProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    juce::StringArray machines { "SWISS 24-TRK", "MASTER 1/2\"", "GERMAN M15" };
    params.push_back (std::make_unique<juce::AudioParameterChoice> ("MACHINE", "Tape Machine", machines, 0));

    params.push_back (std::make_unique<juce::AudioParameterChoice> ("SPEED",  "Tape Speed", juce::StringArray { "15 IPS", "30 IPS" }, 0));
    params.push_back (std::make_unique<juce::AudioParameterChoice> ("EQ_STD", "EQ Standard", juce::StringArray { "NAB", "CCIR" }, 0));

    params.push_back (std::make_unique<juce::AudioParameterFloat> ("FLUX",      "Magnetic Flux", 0.0f, 1.0f, 0.40f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("HEAD_BUMP", "Head Bump",     0.0f, 1.0f, 0.35f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("FLUTTER",   "Wow & Flutter", 0.0f, 1.0f, 0.10f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> ("OUTPUT",    "Output",        0.0f, 1.5f, 1.00f));

    params.push_back (std::make_unique<juce::AudioParameterBool> ("AUTO_GAIN", "Auto Gain", true));
    params.push_back (std::make_unique<juce::AudioParameterBool> ("BYPASS",    "Bypass",    false));

    return { params.begin(), params.end() };
}

void KronosonTapeAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = (juce::uint32) juce::jmax (samplesPerBlock, 4096);
    spec.numChannels = 2;

    headBumpFilter.prepare (spec);
    headBumpFilter.reset();

    airRollOffFilter.prepare (spec);
    airRollOffFilter.reset();

    preEmphasisFilter.prepare (spec);
    preEmphasisFilter.reset();

    deEmphasisFilter.prepare (spec);
    deEmphasisFilter.reset();

    flutterDelay.prepare (spec);
    flutterDelay.reset();

    prevSampleL = 0.0f;
    prevSampleR = 0.0f;
}

bool KronosonTapeAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        || layouts.getMainOutputChannelSet() == juce::AudioChannelSet::mono();
}

void KronosonTapeAudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    int numSamples  = buffer.getNumSamples();
    int numChannels = buffer.getNumChannels();

    if (numChannels <= 0 || numSamples <= 0)
        return;

    float inPeak = 0.0f;
    for (int ch = 0; ch < numChannels; ++ch)
        inPeak = std::max (inPeak, buffer.getRMSLevel (ch, 0, numSamples));
    inputDb.store (juce::Decibels::gainToDecibels (inPeak, -60.0f));

    bool isBypassed = apvts.getRawParameterValue ("BYPASS")->load() > 0.5f;
    if (isBypassed)
    {
        outputDb.store (inputDb.load());
        magneticFlux.store (0.0f);
        return;
    }

    int machineIdx  = static_cast<int> (apvts.getRawParameterValue ("MACHINE")->load());
    int speedIdx    = static_cast<int> (apvts.getRawParameterValue ("SPEED")->load());   // 0 = 15 IPS, 1 = 30 IPS
    int eqStdIdx    = static_cast<int> (apvts.getRawParameterValue ("EQ_STD")->load());  // 0 = NAB, 1 = CCIR
    float flux      = apvts.getRawParameterValue ("FLUX")->load();
    float headBump  = apvts.getRawParameterValue ("HEAD_BUMP")->load();
    float flutter   = apvts.getRawParameterValue ("FLUTTER")->load();
    float output    = apvts.getRawParameterValue ("OUTPUT")->load();
    bool isAutoGain = apvts.getRawParameterValue ("AUTO_GAIN")->load() > 0.5f;

    double sr = getSampleRate();
    if (sr <= 0.0) sr = 44100.0;

    // 1. Resonancia de cabezal (Head Bump real: ~55 Hz en 15 IPS vs ~95 Hz en 30 IPS)
    float bumpFreq = (speedIdx == 0) ? 55.0f : 95.0f;
    float machineBumpScale = (machineIdx == 0) ? 0.65f : (machineIdx == 1) ? 0.35f : 0.50f;
    float bumpGain = 1.0f + headBump * machineBumpScale;
    *headBumpFilter.state = *juce::dsp::IIR::Coefficients<float>::makePeakFilter (sr, bumpFreq, 1.35f, bumpGain);

    // 2. Pre-énfasis de grabación antes de saturar la cinta (NAB satura más agudos que CCIR)
    float preEmphasisFreq = (eqStdIdx == 0) ? 3180.0f : 4500.0f;
    float preEmphasisBoost = (eqStdIdx == 0) ? 1.45f : 1.25f;
    *preEmphasisFilter.state = *juce::dsp::IIR::Coefficients<float>::makeHighShelf (sr, preEmphasisFreq, 0.7f, preEmphasisBoost);
    *deEmphasisFilter.state  = *juce::dsp::IIR::Coefficients<float>::makeHighShelf (sr, preEmphasisFreq, 0.7f, 1.0f / preEmphasisBoost);

    // 3. Caída natural de agudos según velocidad (15 IPS más cálida, 30 IPS extendida hasta 22 kHz)
    float highCutoff = (speedIdx == 0) ? 15500.0f : 21500.0f;
    if (machineIdx == 1) highCutoff += 2000.0f; // Ampex ATR-102 sin transformadores abre más arriba
    *airRollOffFilter.state = *juce::dsp::IIR::Coefficients<float>::makeLowPass (sr, juce::jmin ((float) (sr * 0.48), highCutoff), 0.707f);

    juce::dsp::AudioBlock<float> block (buffer);
    juce::dsp::ProcessContextReplacing<float> context (block);

    headBumpFilter.process (context);
    preEmphasisFilter.process (context);

    // 4. Histéresis Magnética de Cinta + Modulación Mecánica Wow & Flutter
    float driveGain = 1.0f + flux * 4.8f;
    float autoComp  = isAutoGain ? (1.0f / std::pow (driveGain, 0.64f)) : 1.0f;

    // Frecuencias de motor (Wow lento a ~1.4 Hz + Flutter rápido de rodillo a ~11.5 Hz)
    float wowInc     = (float) (juce::MathConstants<double>::twoPi * 1.45 / sr);
    float flutterInc = (float) (juce::MathConstants<double>::twoPi * 11.8 / sr);
    float baseDelaySamples = (float) (sr * 0.004); // 4 ms buffer base para modulación bidireccional

    for (int i = 0; i < numSamples; ++i)
    {
        wowPhase     += wowInc;
        flutterPhase += flutterInc;
        if (wowPhase > juce::MathConstants<float>::twoPi) wowPhase -= juce::MathConstants<float>::twoPi;
        if (flutterPhase > juce::MathConstants<float>::twoPi) flutterPhase -= juce::MathConstants<float>::twoPi;

        float modDepth = flutter * (float) (sr * 0.0018); // Hasta 1.8 ms de oscilación de cinta
        float modOffset = (std::sin (wowPhase) * 0.65f + std::sin (flutterPhase) * 0.35f) * modDepth;
        float readDelay = juce::jmax (1.0f, baseDelaySamples + modOffset);

        for (int ch = 0; ch < numChannels; ++ch)
        {
            float inSample = buffer.getSample (ch, i);

            // Aplicar modulación de velocidad de cinta
            flutterDelay.pushSample (ch, inSample);
            float tapeSample = (flutter > 0.005f) ? flutterDelay.popSample (ch, readDelay) : inSample;

            // Histéresis magnética (memoria de magnetización previa + saturación de 3er y 2do orden)
            float& prev = (ch == 0) ? prevSampleL : prevSampleR;
            float x = (tapeSample + prev * 0.08f * flux) * driveGain;

            float sat = 0.0f;
            if (machineIdx == 0)
            {
                // SWISS 24-TRK (Studer A800): Compresión cálida densa
                sat = std::tanh (x + 0.09f * (x * x));
            }
            else if (machineIdx == 1)
            {
                // MASTER 1/2" (Ampex ATR-102): Curva suave de mastering sin transformadores
                sat = x / std::pow (1.0f + std::pow (std::abs (x), 2.4f), 1.0f / 2.4f);
            }
            else
            {
                // GERMAN M15 (Telefunken Vacodur): Saturación progresiva dulce
                sat = std::tanh (x * 0.92f) + 0.06f * std::tanh (x * 1.8f);
            }

            prev = sat;
            buffer.setSample (ch, i, sat);
        }
    }

    // 5. De-énfasis de reproducción y corte natural de cabezal
    deEmphasisFilter.process (context);
    airRollOffFilter.process (context);

    buffer.applyGain (autoComp * output);

    // 6. Medir salida y flujo magnético para animar el Puente de Cabezales
    float outPeak = 0.0f;
    for (int ch = 0; ch < numChannels; ++ch)
        outPeak = std::max (outPeak, buffer.getRMSLevel (ch, 0, numSamples));

    outputDb.store (juce::Decibels::gainToDecibels (outPeak, -60.0f));
    magneticFlux.store (juce::jlimit (0.0f, 1.0f, outPeak * (0.35f + flux * 1.45f)));
}

juce::AudioProcessorEditor* KronosonTapeAudioProcessor::createEditor()
{
    return new KronosonTapeAudioProcessorEditor (*this);
}

void KronosonTapeAudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void KronosonTapeAudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState (getXmlFromBinary (data, sizeInBytes));
    if (xmlState != nullptr && xmlState->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new KronosonTapeAudioProcessor();
}
