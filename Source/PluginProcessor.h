#pragma once
#include <JuceHeader.h>
#include <array>

class MuseJuiceAudioProcessor : public juce::AudioProcessor
{
public:
    MuseJuiceAudioProcessor();
    ~MuseJuiceAudioProcessor() override = default;

    void prepareToPlay(double, int) override {}
    void releaseResources() override {}
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return "MuseJuice"; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}
    void getStateInformation(juce::MemoryBlock&) override {}
    void setStateInformation(const void*, int) override {}

    void generateAll();
    void regenerateSection(int section);
    bool exportSection(int section, const juce::File& file);
    bool exportAll(const juce::File& folder);
    juce::String getStatus() const { return status; }
    int getBpm() const { return bpm; }
    void setBpm(int value) { bpm = juce::jlimit(60, 200, value); }
    int getDensity() const { return density; }
    void setDensity(int value) { density = juce::jlimit(1, 10, value); }
    const juce::MidiMessageSequence& getSection(int i) const { return sections[(size_t)juce::jlimit(0, 2, i)]; }

private:
    std::array<juce::MidiMessageSequence, 3> sections;
    juce::String status { "Ready. Generate your first MIDI set." };
    int bpm { 140 };
    int density { 5 };
    int seed { 17 };

    juce::MidiMessageSequence makeMain();
    juce::MidiMessageSequence makeVerse(const juce::MidiMessageSequence& main);
    juce::MidiMessageSequence makeIntro(const juce::MidiMessageSequence& main);
    bool writeMidi(const juce::MidiMessageSequence& sequence, const juce::File& file);
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MuseJuiceAudioProcessor)
};
