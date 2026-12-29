namespace tremolo {
PluginEditor::PluginEditor(PluginProcessor& p) : AudioProcessorEditor(&p) {
  background.setImage(juce::ImageCache::getFromMemory(
      assets::Background_png, assets::Background_pngSize));

  logo.setImage(
      juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));
  //logoM.setImage(
  //    juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));
  //logoR.setImage(
  //    juce::ImageCache::getFromMemory(assets::Logo_png, assets::Logo_pngSize));

  addAndMakeVisible(background);
  addAndMakeVisible(logo);
  //addAndMakeVisible(logoM);
  //addAndMakeVisible(logoR);
  addAndMakeVisible(lfoVisualizer);

  // Make sure that before the constructor has finished, you've set the
  // editor's size to whatever you need it to be.
  setSize(540, 270);
}

void PluginEditor::resized() {
  const auto bounds = getLocalBounds();

  background.setBounds(bounds);

  logo.setBounds({16, 16, 105, 24});
  //logoM.setBounds({540/2 - 105/2, 16, 105, 24});
  //logoR.setBounds({560 - 105-32, 16, 105, 24});

  lfoVisualizer.setBounds(18, 149, 504,92);
}
}  // namespace tremolo
