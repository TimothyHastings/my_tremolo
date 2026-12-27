#pragma once

namespace tremolo {
struct Parameters {
  explicit Parameters(juce::AudioProcessor&);
  juce::AudioParameterFloat& rate;
  juce::AudioParameterBool& bypassed;
  juce::AudioParameterFloat& gain;


  JUCE_DECLARE_NON_COPYABLE(Parameters)
};
}  // namespace tremolo
