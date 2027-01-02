namespace tremolo {
PluginEditor::PluginEditor(PluginProcessor& p) : AudioProcessorEditor(&p),
    rateAttachment{p.getParameterRefs().rate, rateSlider},
    depthAttachment{p.getParameterRefs().depth, depthSlider},
    rateAttachment2{p.getParameterRefs().rate, rateSlider2}{

  background.setImage(juce::ImageCache::getFromMemory(
      assets::Background_png, assets::Background_pngSize));

  logo.setImage(
      juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));

  addAndMakeVisible(background);
  addAndMakeVisible(logo);
  addAndMakeVisible(lfoVisualizer);

  depthSlider.setSliderStyle(juce:: Slider:: SliderStyle::Rotary);
    // ------- Experiment with changing look
  depthSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::orange);

  depthSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
  depthSlider.setPopupDisplayEnabled(true, true, this);
  depthSlider.setTextValueSuffix(" dB");
  depthLabel.setJustificationType(juce::Justification::centred);
  depthLabel.attachToComponent(&depthSlider, true);
  depthLabel.setText("Depth", juce::dontSendNotification);
  addAndMakeVisible(depthSlider);

 rateSlider.setSliderStyle(juce:: Slider:: SliderStyle:: Rotary);
 rateSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colours::green);
 rateSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
 rateSlider.setPopupDisplayEnabled(true, true, this);
 rateSlider.setTextValueSuffix(" Hz");
 rateLabel.setJustificationType(juce::Justification::centred);
 rateLabel.attachToComponent(&rateSlider, true);
 rateLabel.setText("Rate", juce::dontSendNotification);
 addAndMakeVisible(rateSlider);

 rateSlider2.setSliderStyle(juce:: Slider:: SliderStyle:: Rotary);
 rateSlider2.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
 rateSlider2.setPopupDisplayEnabled(true, true, this);
 rateSlider2.setTextValueSuffix(" Hz");
 rateLabel2.setJustificationType(juce::Justification::centred);
 rateLabel2.attachToComponent(&rateSlider2, true);
 rateLabel2.setText("Rate", juce::dontSendNotification);
 addAndMakeVisible(rateSlider2);

  lfoCurveWidthSlider.setRange(0, 10,1);
    // Set false, false so not display popup
  lfoCurveWidthSlider.setPopupDisplayEnabled(false, false, this);
  lfoCurveWidthSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
  std::string str = std::to_string(lfoVisualizer.getCurveWidth());
  lfoCurveLabel.setText(str, juce::dontSendNotification);
    // Set the initial value.
  lfoCurveWidthSlider.setValue(lfoVisualizer.getCurveWidth());
  lfoCurveLabel.setJustificationType(juce::Justification::centred);
  lfoCurveLabel.attachToComponent(&lfoCurveWidthSlider, true);

// Update the curve width and label.
  lfoCurveWidthSlider.onValueChange = [this] {
      lfoVisualizer.setCurveWidth(lfoCurveWidthSlider.getValue());
      std::stringstream stream;
      stream << std::fixed << std::setprecision(0) << lfoCurveWidthSlider.getValue();
      std::string str = stream.str();
      lfoCurveLabel.setText(str, juce::dontSendNotification);
  };

  addAndMakeVisible(lfoCurveWidthSlider);

  // Make sure that before the constructor has finished, you've set the
  // editor's size to whatever you need it to be.
  setSize(540, 300);
}

void PluginEditor::resized() {
  const auto bounds = getLocalBounds();

  background.setBounds(bounds);
  logo.setBounds({16, 16, 105, 24});

  depthSlider.setBounds(50, 50, 70, 70);
  rateSlider.setBounds(250, 50, 70, 70);
  rateSlider2.setBounds(400, 50, 70, 70);

  lfoCurveWidthSlider.setBounds(50, 270, 100, 40);
    //lfoCurveWidthSlider.setBounds(50, 270, 100, 40);

  lfoVisualizer.setBounds(18, 169, 504,92);
    //lfoVisualizer.setBounds(18, 169, 504,92);
}
}  // namespace tremolo
