#pragma once

namespace tremolo {
  struct Parameters {
    explicit Parameters(juce::AudioProcessor&);
    juce::AudioParameterFloat& rate;
    juce::AudioParameterFloat& depth;
    juce::AudioParameterBool& bypassed;
    juce::AudioParameterFloat& gain;
    juce::AudioParameterChoice& waveform;

    JUCE_DECLARE_NON_COPYABLE(Parameters)
  };
}  // namespace tremolo