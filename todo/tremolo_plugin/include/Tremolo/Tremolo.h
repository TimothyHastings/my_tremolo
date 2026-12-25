#pragma once

namespace tremolo {
class Tremolo {
public:
  Tremolo(){
    lfo.setFrequency(5.f /*Hz */, true);
    //lfo.setFrequency(440.0, true);  // Test with 440 Hz
  }
  void prepare(double sampleRate, int expectedMaxFramesPerBlock) {
    const juce::dsp::ProcessSpec processSpec{
      .sampleRate = sampleRate,
      .maximumBlockSize = static_cast<juce::uint32>(expectedMaxFramesPerBlock),
      .numChannels = 1,
    };
    lfo.prepare(processSpec);
  }

  void process(juce::AudioBuffer<float>& buffer) noexcept {
    // for each frame
    for (const auto frameIndex : std::views::iota(0, buffer.getNumSamples())) {
      // Generate the LFO value
      const auto lfoValue = lfo.processSample(0.f);

      // Calculate modulation depth and value
      //constexpr auto modulationDepth = 0.4f;
      // Set higher for guaranteed amplitude.
      constexpr auto modulationDepth = 0.8f;
      //const auto modulationValue = modulationDepth + lfoValue + 1.f;
      // Guarantee output sample has the same or lower amplitude to the input signal.
      const auto halfDepth = 0.5f * modulationDepth;
      const auto modulationValue = halfDepth * lfoValue + (1.0f - halfDepth);


      // for each channel sample in the frame
      for (const auto channelIndex :
           std::views::iota(0, buffer.getNumChannels())) {
        // get the input sample
        const auto inputSample = buffer.getSample(channelIndex, frameIndex);

        // modulate the sample
        const auto outputSample = inputSample * modulationValue;
        //const auto outputSample = 0.1f * lfoValue;  // Test

        // set the output sample
        buffer.setSample(channelIndex, frameIndex, outputSample);
      }
    }
  }

  void reset() noexcept {
    lfo.reset();
  }

private:
  // You should put class members and private functions here
  juce::dsp::Oscillator<float> lfo{[](auto phase){return std::sin(phase);}};
};
}  // namespace tremolo
