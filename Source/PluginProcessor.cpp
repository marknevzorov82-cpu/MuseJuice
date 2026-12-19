#include "PluginProcessor.h"
#include "PluginEditor.h"
#include <random>

MuseJuiceAudioProcessor::MuseJuiceAudioProcessor()
    : AudioProcessor(BusesProperties().withOutput("Output", juce::AudioChannelSet::stereo(), true))
{
}

bool MuseJuiceAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        || layouts.getMainOutputChannelSet() == juce::AudioChannelSet::mono();
}

void MuseJuiceAudioProcessor::processBlock(juce::AudioBuffer<float>& audio, juce::MidiBuffer& midi)
{
    juce::ScopedNoDenormals noDenormals;
    for (int channel = 0; channel < audio.getNumChannels(); ++channel)
        audio.clear(channel, 0, audio.getNumSamples());
    juce::ignoreUnused(midi);
}

juce::MidiMessageSequence MuseJuiceAudioProcessor::makeMain()
{
    juce::MidiMessageSequence seq;
    std::mt19937 rng((unsigned)seed++);
    const int scale[] = {0, 2, 3, 5, 7, 8, 10}; // natural minor
    const int bars = 4;
    const double beat = 60.0 / (double)bpm;
    const int steps = bars * 4;
    int pitch = 60 + scale[3];
    for (int step = 0; step < steps; ++step)
    {
        const bool play = (step % 4 == 0) || ((rng() % 10) < (unsigned)density);
        if (!play) continue;
        int degree = (int)(rng() % 7);
        if (step % 4 == 0) degree = (step == 0 || step == 8) ? 0 : 4;
        pitch = 60 + scale[degree] + ((rng() % 3 == 0) ? 12 : 0);
        const double start = step * beat;
        const double length = beat * ((rng() % 4 == 0) ? 0.75 : 0.45);
        auto on = juce::MidiMessage::noteOn(1, pitch, (juce::uint8)(82 + rng() % 36));
        auto off = juce::MidiMessage::noteOff(1, pitch);
        on.setTimeStamp(start); off.setTimeStamp(start + length);
        seq.addEvent(on); seq.addEvent(off);
    }
    seq.updateMatchedPairs();
    return seq;
}

juce::MidiMessageSequence MuseJuiceAudioProcessor::makeVerse(const juce::MidiMessageSequence& main)
{
    juce::MidiMessageSequence seq;
    std::mt19937 rng((unsigned)seed++);
    const double beat = 60.0 / (double)bpm;
    for (int i = 0; i < main.getNumEvents(); ++i)
    {
        const auto& msg = main.getEventPointer(i)->message;
        if (!msg.isNoteOn()) continue;
        int pitch = msg.getNoteNumber();
        if (rng() % 3 == 0) pitch += (rng() % 2 == 0) ? 2 : -2;
        double start = msg.getTimeStamp() + ((rng() % 4 == 0) ? beat * 0.5 : 0.0);
        auto on = juce::MidiMessage::noteOn(1, juce::jlimit(48, 84, pitch), msg.getVelocity());
        auto off = juce::MidiMessage::noteOff(1, on.getNoteNumber());
        on.setTimeStamp(start); off.setTimeStamp(start + beat * 0.4);
        seq.addEvent(on); seq.addEvent(off);
    }
    seq.updateMatchedPairs();
    return seq;
}

juce::MidiMessageSequence MuseJuiceAudioProcessor::makeIntro(const juce::MidiMessageSequence& main)
{
    juce::MidiMessageSequence seq;
    const double beat = 60.0 / (double)bpm;
    int added = 0;
    for (int i = 0; i < main.getNumEvents() && added < 8; ++i)
    {
        const auto& msg = main.getEventPointer(i)->message;
        if (!msg.isNoteOn()) continue;
        const int pitch = msg.getNoteNumber();
        auto on = juce::MidiMessage::noteOn(1, pitch, (juce::uint8)90);
        auto off = juce::MidiMessage::noteOff(1, pitch);
        const double start = added * beat * 0.5;
        on.setTimeStamp(start); off.setTimeStamp(start + beat * 0.35);
        seq.addEvent(on); seq.addEvent(off);
        ++added;
    }
    seq.updateMatchedPairs();
    return seq;
}

void MuseJuiceAudioProcessor::generateAll()
{
    sections[0] = makeMain();
    sections[1] = makeVerse(sections[0]);
    sections[2] = makeIntro(sections[0]);
    status = "Generated MAIN, VERSE and INTRO.";
}

void MuseJuiceAudioProcessor::regenerateSection(int section)
{
    if (section == 0) {
        sections[0] = makeMain();
        sections[1] = makeVerse(sections[0]);
        sections[2] = makeIntro(sections[0]);
        status = "MAIN regenerated; related sections refreshed.";
    } else if (section == 1) {
        if (sections[0].getNumEvents() == 0) sections[0] = makeMain();
        sections[1] = makeVerse(sections[0]);
        status = "VERSE regenerated.";
    } else {
        if (sections[0].getNumEvents() == 0) sections[0] = makeMain();
        sections[2] = makeIntro(sections[0]);
        status = "INTRO regenerated.";
    }
}

bool MuseJuiceAudioProcessor::writeMidi(const juce::MidiMessageSequence& sequence, const juce::File& file)
{
    juce::MidiFile midiFile;
    midiFile.setTicksPerQuarterNote(960);
    juce::MidiMessageSequence track;
    auto tempoEvent = juce::MidiMessage::tempoMetaEvent((int)(60000000.0 / (double)bpm));
    tempoEvent.setTimeStamp(0.0);
    track.addEvent(tempoEvent);
    const double ticksPerSecond = 960.0 * (double)bpm / 60.0;
    for (int i = 0; i < sequence.getNumEvents(); ++i) {
        auto msg = sequence.getEventPointer(i)->message;
        msg.setTimeStamp(msg.getTimeStamp() * ticksPerSecond);
        track.addEvent(msg);
    }
    track.updateMatchedPairs();
    midiFile.addTrack(track);
    juce::FileOutputStream stream(file);
    if (!stream.openedOk()) return false;
    return midiFile.writeTo(stream);
}

bool MuseJuiceAudioProcessor::exportSection(int section, const juce::File& file)
{
    const bool ok = writeMidi(sections[(size_t)juce::jlimit(0, 2, section)], file);
    status = ok ? "MIDI exported: " + file.getFileName() : "Could not write MIDI file.";
    return ok;
}

bool MuseJuiceAudioProcessor::exportAll(const juce::File& folder)
{
    folder.createDirectory();
    const juce::String names[] = { "MuseJuice_MAIN.mid", "MuseJuice_VERSE.mid", "MuseJuice_INTRO.mid" };
    bool ok = true;
    for (int i = 0; i < 3; ++i)
        ok = exportSection(i, folder.getChildFile(names[i])) && ok;
    status = ok ? "All three MIDI files exported." : "One or more MIDI exports failed.";
    return ok;
}

juce::AudioProcessorEditor* MuseJuiceAudioProcessor::createEditor()
{
    return new MuseJuiceAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MuseJuiceAudioProcessor();
}
