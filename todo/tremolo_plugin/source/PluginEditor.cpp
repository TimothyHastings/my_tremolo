namespace tremolo {
PluginEditor::PluginEditor(PluginProcessor& p) : AudioProcessorEditor(&p) {
  background.setImage(juce::ImageCache::getFromMemory(
      assets::Background_png, assets::Background_pngSize));

  logo.setImage(
      juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));

  addAndMakeVisible(background);
  addAndMakeVisible(logo);
  addAndMakeVisible(lfoVisualizer);
  rateSlider.setSliderStyle(juce:: Slider:: SliderStyle:: Rotary);
  rateSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
  rateSlider.setPopupDisplayEnabled(true, true, this);
  rateSlider.setRange(1,30,0.5);
  rateSlider.onValueChange = [this] {
      //DBG("Rate slider value: " << rateSlider.getValue());
  };
  rateSlider.setTextValueSuffix(" Hz");
  addAndMakeVisible(rateSlider);

  lfoCurveWidthSlider.setRange(0, 10,1);
    // Set false, false so not display popup
  lfoCurveWidthSlider.setPopupDisplayEnabled(false, false, this);
  lfoCurveWidthSlider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
  // Not required if using label.
  // lfoCurveWidthSlider.setTextValueSuffix("");
  lfoCurveLabel.setText("4", juce::dontSendNotification);
    // Set the initial value.
  lfoCurveWidthSlider.setValue(lfoVisualizer.getCurveWidth());
  lfoCurveLabel.setJustificationType(juce::Justification::centred);
  lfoCurveLabel.attachToComponent(&lfoCurveWidthSlider, true);

// Update the curve width and label.
  lfoCurveWidthSlider.onValueChange = [this] {
      lfoVisualizer.setCurveWidth(lfoCurveWidthSlider.getValue());
      std::stringstream stream;
      stream << std::fixed << std::setprecision(0) << lfoCurveWidthSlider.getValue();
      std::string s = stream.str();
      lfoCurveLabel.setText(s, juce::dontSendNotification);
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

  auto rateSliderBounds = bounds;
  rateSliderBounds.removeFromLeft(230);
  rateSliderBounds.removeFromRight(230);
  rateSliderBounds.removeFromTop(30);
  rateSliderBounds.removeFromBottom(180);
  rateSlider.setBounds(rateSliderBounds);

  lfoCurveWidthSlider.setBounds(50, 270, 100, 40);

  lfoVisualizer.setBounds(18, 169, 504,92);
    //lfoVisualizer.setBounds(18, 149, 504,92);
}
}  // namespace tremolo
