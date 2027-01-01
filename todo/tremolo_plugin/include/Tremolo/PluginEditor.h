#pragma once
#include "LfoVisualizer.h"

namespace tremolo {
class PluginEditor : public juce::AudioProcessorEditor {
public:
  explicit PluginEditor(PluginProcessor&);

  void resized() override;

private:
  class RateSliderListener : public juce::Slider::Listener {
  public:
    RateSliderListener(juce::Slider& s) : slider{s} {
      s.addListener(this);
    }

    ~RateSliderListener() override {
      slider.removeListener(this);
    }

    void sliderValueChanged(juce::Slider* s) override{
     DBG("Rate slider value: " << s->getValue());
    }
  private:
    juce::Slider& slider;
  };
  juce::ImageComponent background;
  juce::ImageComponent logo;

  juce::Slider rateSlider;
  RateSliderListener rateSliderListener{rateSlider};

  juce::Slider lfoCurveWidthSlider;
  juce::Label lfoCurveLabel; // Label attached to slider
  LfoVisualizer lfoVisualizer;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};
}  // namespace tremolo
