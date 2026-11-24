# synth0nms

## Overview

`synth0nms` is a polyphonic digital audio synthesiser written in C++ using the JUCE audio framework and CMake build system.
It is intended to be used either standalone or as a MIDI instrument plugin in a Digital Audio Workstation (DAW).
It currently supports 3 voice polyphony and features 3 "channels" per voice.
Each channel has:
- A blended sound from a pair of oscillators. The blend is in the range [0.0..1.0] where 0.0 is 100% oscillator A and 1.0 is 100% oscillator B. The oscillator frequencies can either be controlled by user input (MIDI keyboard) or with a frequency slider. This is toggled with a button and defaults to keyboard input. There is also Detune support.
- A Low Frequency Oscillator (LFO) for modulation.
- An Attack, Decay, Sustain and Release (ADSR) envelope for modulation.
- A Filter with Cutoff and Resonance controls for tone shaping.
- A gain stage module to control gain/amplitude. 
The output from all channels are summed and written to the audio buffer. Each channel can be enabled/disabled - channel 1 is enabled by default.

## Structure

Assets (images etc.) are stored in the `assets` folder. 
Source code is stored in the `source` folder.

`source/processing` folder is for audio/DSP 'backend' code:
 - `generators`: Components that produce samples (e.g. oscillators/envelopes)
 - `modifiers`: Components that modify existing samples (e.g. filters)
 - `modules`: Generators and modifiers from previous iterations - ignore this folder unless issues need to be fixed
 - `unused`: Utility code not currently used - ignore this folder unless issues need to be fixed
 - `utilities`: General purpose helper classes
`source/ui` folder is for visual 'frontend' code.

`Synth0nmsAudioProcessor` is the root processing class implementing `juce::AudioProcessor`.
Most audio processing is delegated to the `Synthesiser` class to keep the audio processor class manageable.
`Synth0nmsEditor` is the root UI class implementing `juce::AudioProcessorEditor`.
Most UI management is delegated to the `SynthesiserComponent` class to keep the audio processor editor class manageable.

## Submodules

Third party libraries are included as git submodules. The following submodules are used:
- [cmake-includes](https://github.com/sudara/pamplejuce) - CMake Includes for Pamplejuce
- [JUCE](https://juce.com/) - C++ framework for audio and GUI

Do not make changes to the contents of the submodules.

## State Management

The `juce::AudioProcessorValueTreeState` object is wrapped in custom class `Synth0nmsState`. All parameters are initialised here and pointers to the parameters are captured as public properties to simplify value retrieval. The 

## User Interface 

The UI is written using JUCE GUI components. Layout is currently handled by calculating absolute positions.
The `Synth0nmsState` instance is passed to all components to allow them to register their control attachments.

## Planned features

- A master fader controlling the amplitude of the summed samples with master volume (gain stage), ADSR envelope and RMS metering