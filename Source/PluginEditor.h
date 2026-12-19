#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class MuseJuiceAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit MuseJuiceAudioProcessorEditor(MuseJuiceAudioProcessor&);
    void paint(juce::Graphics&) override;
    void resized() override;
private:
    MuseJuiceAudioProcessor& processor;
    juce::Label heading, bpmLabel, densityLabel, statusLabel;
    juce::Slider bpmSlider, densitySlider;
    juce::TextButton generateButton { "GENERATE ALL" };
    std::array<juce::TextButton, 3> regenButtons {{
        juce::TextButton("REGENERATE MAIN"),
        juce::TextButton("REGENERATE VERSE"),
        juce::TextButton("REGENERATE INTRO")
    }};
    std::array<juce::TextButton, 3> exportButtons {{
        juce::TextButton("EXPORT MAIN"),
        juce::TextButton("EXPORT VERSE"),
        juce::TextButton("EXPORT INTRO")
    }};
    juce::TextButton exportAllButton { "EXPORT ALL MIDI" };
    void chooseExport(int section);
    void chooseExportAll();
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MuseJuiceAudioProcessorEditor)
};
