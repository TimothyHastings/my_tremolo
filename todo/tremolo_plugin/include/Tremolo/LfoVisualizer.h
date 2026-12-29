//
// Created by Tim Macbook Air on 29/12/2026.
//
#pragma once

namespace tremolo {
    class LfoVisualizer : public juce::Component {
    public:
        void resized() override {

        }
        void paint (juce:: Graphics& g) override {
            //const auto strokeWidth = 4.0f;
            //const auto halfHeight = getHeight() / 2;
            //const auto amplitude = halfHeight - strokeWidth / 2;

            //juce::Path sine;
            sine.startNewSubPath(0.f, halfHeight + amplitude * std::sin(0.f));
            for (const auto &x: std::views::iota(1, getWidth())) {
                sine.lineTo(x, halfHeight + amplitude * std::sin(0.1 * x));;
            }
            g.setColour(juce::Colours::orange);
            g.strokePath(sine, juce::PathStrokeType(strokeWidth));
        }
    private:

        // Calculate at construction.
        float strokeWidth = 4.0f;
        float halfHeight = 46; //getHeight() / 2;
        float amplitude = halfHeight - strokeWidth/2;

        juce::Path sine;
    };

}
