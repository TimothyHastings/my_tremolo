#pragma once
#include "LfoVisualizer.h"

namespace tremolo {
class PluginEditor : public juce::AudioProcessorEditor {
public:
  explicit PluginEditor(PluginProcessor&);

  void resized() override;

private:
  juce::ImageComponent background;
  juce::ImageComponent logo;

  juce::Slider rateSlider;
  juce::Label rateLabel;
  juce::SliderParameterAttachment rateAttachment;

  juce::Slider rateSlider2;
  juce::Label rateLabel2;
  juce::SliderParameterAttachment rateAttachment2;


  juce::Slider depthSlider;
  juce::Label depthLabel;
  juce::SliderParameterAttachment depthAttachment;

  juce::Slider lfoCurveWidthSlider;
  juce::Label lfoCurveLabel; // Label attached to slider
  LfoVisualizer lfoVisualizer;

  JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};
}  // namespace tremolo
