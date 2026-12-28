
namespace tremolo {
  namespace {
    auto& addParameterToProcessor(juce::AudioProcessor& processor, auto parameter) {
        auto& result = *parameter;
        processor.addParameter(parameter.release());
        return result;
    }

    juce::AudioParameterFloat& createModulationRateParameter(
        juce::AudioProcessor& processor) {
      constexpr auto versionHint = 1;
      return addParameterToProcessor(
          processor,
          std::make_unique<juce::AudioParameterFloat>(
              juce::ParameterID{"modulation.rate", versionHint}, "Modulation rate",
              juce::NormalisableRange<float>{0.1f, 20.f, 0.01f, 0.4f}, 5.f,
              juce::AudioParameterFloatAttributes{}.withLabel("Hz")));
    }

      juce::AudioParameterFloat& createModulationDepthParameter(
        juce::AudioProcessor& processor) {
        constexpr auto versionHint = 1;
        return addParameterToProcessor(
            processor,
            std::make_unique<juce::AudioParameterFloat>(
                juce::ParameterID{"modulation.depth", versionHint}, "Modulation depth",
                juce::NormalisableRange<float>{0.f, 1.f, 0.01f}, 0.5f,
                juce::AudioParameterFloatAttributes{}.withLabel("")));
    }

    juce::AudioParameterBool& createBypassedParameter(
        juce::AudioProcessor& processor) {
      constexpr auto versionHint = 1;
      return addParameterToProcessor(
          processor,
          std::make_unique<juce::AudioParameterBool>(
              juce::ParameterID{"bypassed", versionHint}, "Bypass", false));
    }

      juce::AudioParameterFloat& createGainParameter(
          juce::AudioProcessor& processor) {
        constexpr auto versionHint = 1;
        return addParameterToProcessor(
            processor,
            std::make_unique<juce::AudioParameterFloat>(
                juce::ParameterID{"gain", versionHint}, "Gain Adjust",
                juce::NormalisableRange<float> (.0f, 1.0f), // parameter range
                  .5f));
    }

    juce::AudioParameterChoice& createWaveformParameter(
        juce::AudioProcessor& processor) {
      constexpr auto versionHint = 1;
      return addParameterToProcessor(
          processor,
          std::make_unique<juce::AudioParameterChoice>(
              juce::ParameterID{"modulation.waveform", versionHint},
              "Modulation Waveform", juce::StringArray{"Sine", "Triangle"}, 0));
    }
  }  // namespace

  Parameters::Parameters(juce::AudioProcessor& processor)
      : rate{createModulationRateParameter(processor)},
        depth{createModulationDepthParameter(processor)},
        bypassed{createBypassedParameter(processor)},
        gain{createGainParameter(processor)},
        waveform{createWaveformParameter(processor)}

        {}
}  // namespace tremolo