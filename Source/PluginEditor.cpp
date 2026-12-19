#include "PluginEditor.h"

MuseJuiceAudioProcessorEditor::MuseJuiceAudioProcessorEditor(MuseJuiceAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(620, 430);
    heading.setText("MUSEJUICE", juce::dontSendNotification);
    heading.setFont(juce::Font(juce::FontOptions(30.0f, juce::Font::bold)));
    heading.setColour(juce::Label::textColourId, juce::Colour(0xffffd78a));
    addAndMakeVisible(heading);

    bpmLabel.setText("BPM", juce::dontSendNotification);
    densityLabel.setText("DENSITY", juce::dontSendNotification);
    addAndMakeVisible(bpmLabel); addAndMakeVisible(densityLabel);
    for (auto* s : { &bpmSlider, &densitySlider }) {
        s->setSliderStyle(juce::Slider::LinearHorizontal);
        s->setTextBoxStyle(juce::Slider::TextBoxRight, false, 55, 24);
        addAndMakeVisible(*s);
    }
    bpmSlider.setRange(60, 200, 1); bpmSlider.setValue(processor.getBpm());
    bpmSlider.onValueChange = [this] { processor.setBpm((int)bpmSlider.getValue()); };
    densitySlider.setRange(1, 10, 1); densitySlider.setValue(processor.getDensity());
    densitySlider.onValueChange = [this] { processor.setDensity((int)densitySlider.getValue()); };

    addAndMakeVisible(generateButton);
    generateButton.onClick = [this] { processor.generateAll(); statusLabel.setText(processor.getStatus(), juce::dontSendNotification); };
    for (int i = 0; i < 3; ++i) {
        addAndMakeVisible(regenButtons[(size_t)i]);
        regenButtons[(size_t)i].onClick = [this, i] { processor.regenerateSection(i); statusLabel.setText(processor.getStatus(), juce::dontSendNotification); };
        addAndMakeVisible(exportButtons[(size_t)i]);
        exportButtons[(size_t)i].onClick = [this, i] { chooseExport(i); };
    }
    addAndMakeVisible(exportAllButton);
    exportAllButton.onClick = [this] { chooseExportAll(); };
    statusLabel.setText(processor.getStatus(), juce::dontSendNotification);
    statusLabel.setColour(juce::Label::textColourId, juce::Colours::lightgrey);
    addAndMakeVisible(statusLabel);
}

void MuseJuiceAudioProcessorEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff17151f));
    g.setColour(juce::Colour(0xff7047a8)); g.fillRoundedRectangle(18.0f, 18.0f, 584.0f, 394.0f, 16.0f);
    g.setColour(juce::Colour(0xff201c2b)); g.fillRoundedRectangle(22.0f, 22.0f, 576.0f, 386.0f, 14.0f);
    g.setColour(juce::Colour(0xffffd78a)); g.drawFittedText("THREE CONNECTED MIDI IDEAS", 28, 62, 560, 24, juce::Justification::centred, 1);
    const juce::String labels[] = { "01  MAIN / CHORUS", "02  VERSE / VARIATION", "03  INTRO" };
    for (int i = 0; i < 3; ++i) {
        auto r = juce::Rectangle<int>(34, 178 + i * 58, 552, 48);
        g.setColour(juce::Colour(0xff30283d)); g.fillRoundedRectangle(r.toFloat(), 7.0f);
        g.setColour(juce::Colour(0xffe6d9c5)); g.drawText(labels[i], r.reduced(12), juce::Justification::centredLeft);
    }
}

void MuseJuiceAudioProcessorEditor::resized()
{
    heading.setBounds(30, 26, 300, 38);
    bpmLabel.setBounds(34, 95, 48, 24); bpmSlider.setBounds(80, 92, 190, 28);
    densityLabel.setBounds(310, 95, 72, 24); densitySlider.setBounds(385, 92, 190, 28);
    generateButton.setBounds(34, 130, 552, 38);
    for (int i = 0; i < 3; ++i) {
        regenButtons[(size_t)i].setBounds(300, 188 + i * 58, 150, 28);
        exportButtons[(size_t)i].setBounds(458, 188 + i * 58, 118, 28);
    }
    exportAllButton.setBounds(34, 356, 552, 30);
    statusLabel.setBounds(34, 389, 552, 20);
}

void MuseJuiceAudioProcessorEditor::chooseExport(int section)
{
    const juce::String names[] = {
        "MuseJuice_main.mid",
        "MuseJuice_verse.mid",
        "MuseJuice_intro.mid"
    };

    auto chooser = std::make_shared<juce::FileChooser>(
        "Export MIDI",
        juce::File::getSpecialLocation(
            juce::File::userMusicDirectory
        ).getChildFile(names[section]),
        "*.mid"
    );

    chooser->launchAsync(
        juce::FileBrowserComponent::saveMode |
        juce::FileBrowserComponent::canSelectFiles,
        [this, chooser, section](const juce::FileChooser& fc)
        {
            const auto result = fc.getResult();

            if (result != juce::File{})
            {
                processor.exportSelection(section, result);
                statusLabel.setText(
                    processor.getStatus(),
                    juce::dontSendNotification
                );
            }
        }
    );
}

void MuseJuiceAudioProcessorEditor::chooseExportAll()
{
    juce::FileChooser chooser("Choose folder for the three MIDI files", juce::File::getSpecialLocation(juce::File::userMusicDirectory), "");
    if (chooser.browseForDirectory()) processor.exportAll(chooser.getResult());
    statusLabel.setText(processor.getStatus(), juce::dontSendNotification);
}
