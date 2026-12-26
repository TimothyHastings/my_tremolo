#pragma once

namespace tremolo {
  class Tremolo {
  public:
    enum class LfoWaveform : size_t{
      sine = 0,
      triangle = 1,
    };
    Tremolo(){
      //lfo.setFrequency(5.f /*Hz */, true);
      //lfo.setFrequency(440.0, true);  // Test with 440 Hz
      for (auto& lfo : lfos) {
        lfo.setFrequency(5.0f);
      }
    }

    void setLfoWaveform(LfoWaveform waveform) {
      jassert(waveform == LfoWaveform::sine || waveform == LfoWaveform::triangle);
      lfoToSet = waveform;
    }

    void setModeulationRate(float rate) {
      for (auto& lfo : lfos) {
        lfo.setFrequency(rate);
      }
    }

    void prepare(double sampleRate, int expectedMaxFramesPerBlock) {
      const juce::dsp::ProcessSpec processSpec{
        .sampleRate = sampleRate,
        .maximumBlockSize = static_cast<juce::uint32>(expectedMaxFramesPerBlock),
        .numChannels = 1,
      };
      //lfo.prepare(processSpec);
      for (auto& lfo : lfos) {
        lfo.prepare(processSpec);
      }
    }

    void process(juce::AudioBuffer<float>& buffer) noexcept {
      // for each frame
      // Ensure smooth transition of oscillator types.
      updateLfoWaveform();

      for (const auto frameIndex : std::views::iota(0, buffer.getNumSamples())) {
        // Generate the LFO value
        //const auto lfoValue = lfo.processSample(0.f);
        const auto lfoValue=getNextLfoValue();

        // Calculate modulation depth and value
        constexpr auto modulationDepth = 0.4f;
        // Set higher for guaranteed amplitude.
        //constexpr auto modulationDepth = 0.8f;
        //const auto modulationValue = modulationDepth + lfoValue + 1.f;
        // Guarantee output sample has the same or lower amplitude to the input signal.
        //const auto halfDepth = 0.5f * modulationDepth;
        const auto modulationValue = modulationDepth * lfoValue + 1.f;;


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
      //lfo.reset();
      for (auto& lfo : lfos) {
        lfo.reset();
      }
    }

  private:
    float getNextLfoValue() {
      return lfos[juce::toUnderlyingType(currentLfo)].processSample(0.f);
    }

    void updateLfoWaveform() {
      if (currentLfo != lfoToSet) {
        currentLfo = lfoToSet;
      }
    }

    static float triangle(float phase) {
      // offset the phase by pi/2 to return 0 if phase equals 0
      // and match the sine waveform
      // (otherwise, the waveform starts at 1)
      const auto offsetPhase = phase - juce::MathConstants<float>::halfPi;

      // Source:
      // https://thewolfsound.com/sine-saw-square-triangle-pulse-basic-waveforms-in-synthesis/#triangle
      const auto ft = offsetPhase / juce::MathConstants<float>::twoPi;
      return 4.f * std::abs(ft - std::floor(ft + 0.5f)) - 1.f;
    }
    // You should put class members and private functions here
    //juce::dsp::Oscillator<float> lfo{[](auto phase){return std::sin(phase);}};
    std::array<juce::dsp::Oscillator<float>, 2u> lfos{
      juce::dsp::Oscillator<float>{[](auto phase) {
        // start phase is -pi -> change it to 0 to match the mathematical sine
        return std::sin(phase + juce::MathConstants<float>::pi);
      }},
      juce::dsp::Oscillator<float>{triangle}};

    LfoWaveform currentLfo = LfoWaveform::sine;
    LfoWaveform lfoToSet = currentLfo;
    };
}  // namespace tremolo