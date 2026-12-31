//
// Created by Tim Macbook Air on 29/12/2026.
//
#pragma once

namespace tremolo {
    enum WaveformType {
        sine = 0,
        triangle = 1,
    };

    class LfoVisualizer : public juce::Component {
    public:
        void setWaveformType (WaveformType waveformType) {
            waveType =waveformType;
        }

        void setCurveWidth (float width) {
            strokeWidth = width;
            //DBG("Curve Width set to %f" << width);
            repaint();
        }

        float getCurveWidth () {
            return strokeWidth;
        }

        void drawSineWaveForm() {
            sine.startNewSubPath(0.f, halfHeight + amplitude * std::sin(0.f));
            for (const auto &x: std::views::iota(1, getWidth())) {
                sine.lineTo(x, halfHeight + amplitude * std::sin(0.1 * x));
            }
        }


        void drawTriangleWaveForm (juce::Graphics& g, juce::Rectangle<float> bounds, float cycles, float phaseOffset)
        {
            juce::Path wavePath;
            //auto width = bounds.getWidth();
            auto centerY = bounds.getCentreY();
            //auto amplitude = bounds.getHeight() * 0.45f;

            for (int x = 0; x <= (int) width; ++x)
            {
                // Normalized position [0.0, 1.0] across the component
                float normX = (float) x / width;

                // Calculate wrapped phase [0.0, 1.0)
                float phase = std::fmod (normX * cycles + phaseOffset, 1.0f);
                if (phase < 0.0f) phase += 1.0f;

                // Standard bipolar triangle math: -1.0 to +1.0
                float sample = 1.0f - 4.0f * std::abs (std::round (phase - 0.25f) - (phase - 0.25f));

                // Invert sample for screen Y coordinates
                float drawX = bounds.getX() + (float) x;
                float drawY = centerY - (sample * amplitude);

                if (x == 0)
                    wavePath.startNewSubPath (drawX, drawY);
                else
                    wavePath.lineTo (drawX, drawY);
            }

            g.setColour (juce::Colours::orange);
            g.strokePath (wavePath, juce::PathStrokeType (strokeWidth));
        }

        void resized() override {

        }

        void paint (juce:: Graphics& g) override {
            // Set the pen stroke
            g.setColour(juce::Colours::orange);
            g.strokePath(sine, juce::PathStrokeType(strokeWidth));

            // Draw sine or triangle waveform
            if (waveType==WaveformType::sine) {
                drawSineWaveForm();
            }
            else {
                juce::Rectangle<float> rect(0, 0, width, height);
                drawTriangleWaveForm(g, rect, 8, 0);
            }
        }
    private:
        // Change to sine or triangle
        WaveformType waveType = WaveformType::triangle;
        float strokeWidth = 4.0f;
        float height = 92.0f;
        float halfHeight = height / 2.0f;
        float amplitude = halfHeight - strokeWidth/2.f;
        float width = 500;
        juce::Path sine;
    };

}
