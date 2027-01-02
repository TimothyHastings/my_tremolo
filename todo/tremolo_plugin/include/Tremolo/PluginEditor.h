#pragma once
#include "LfoVisualizer.h"

namespace tremolo {
class PluginEditor : public juce::AudioProcessorEditor {
public:
  explicit PluginEditor(PluginProcessor&);

  void resized() override;

private:
  /* using attachment approach
  class RateSliderListener : public juce::Slider::Listener {
  public:

    RateSliderListener(juce::AudioParameterFloat& p, juce::Slider& s) : parameter{p}, slider{s} {
      s.addListener(this);
    }

    ~RateSliderListener() override {
      slider.removeListener(this);
    }

    void sliderValueChanged(juce::Slider* s) override{
     DBG("Rate slider value: " << s->getValue());
      parameter = static_cast<float>(s->getValue());
    }
  private:
    juce::AudioParameterFloat& parameter;
    juce::Slider& slider;
  };
  */
  juce::ImageComponent background;
  juce::ImageComponent logo;

  juce::Slider rateSlider;
  juce::Label rateLabel;
  juce::SliderParameterAttachment rateAttachment;

  juce::Slider depthSlider;
  juce::Label depthLabel;
  juce::SliderParameterAttachment depthAttachment;

  juce::Slider lfoCurveWidthSlider;
  juce::Label lfoCurveLabel; // Label attached to slider
  LfoVisualizer lfoVisualizer;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};
}  // namespace tremolo
