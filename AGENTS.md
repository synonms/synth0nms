# synth0nms

## Overview

`synth0nms` is a polyphonic digital audio synthesiser written in C++ using the JUCE audio framework and CMake build system.
It is intended to be used either standalone or as a MIDI instrument plugin in a Digital Audio Workstation (DAW).
It currently supports 16 voice polyphony and features 3 "channels" per voice.
Each channel has:
- A Low Frequency Oscillator (LFO) for frequency and filter modulation.
- A blended sound from a pair of oscillators. The blend is in the range [0.0..1.0] where 0.0 is 100% oscillator A and 1.0 is 100% oscillator B. There is also Detune support.
- A Filter with Cutoff and Resonance controls for tone shaping.
- An Attack, Decay, Sustain and Release (ADSR) envelope for amplitude modulation.
- A gain stage module to control gain/amplitude. 
The output from all channels are summed and written to the audio buffer. Each channel can be enabled/disabled - channel 1 is enabled by default.
The summed output from the channels is then routed through an output stage with master gain and metering. 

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

The `juce::AudioProcessorValueTreeState` object is wrapped in custom class `Synth0nmsState`. All parameters are initialised here and pointers to the parameters are captured as public properties to simplify value retrieval. 

## User Interface 

The UI is written using JUCE GUI components. Layout is currently handled by calculating absolute positions.
The `Synth0nmsState` instance is passed to all components to allow them to register their control attachments.
The `SynthesiserComponent` is the top level component and lays out the 3 oscillator channels, the master fader and the embedded keyboard.

<table>
 <tr>
  <td>CHANNEL 1</td>
  <td rowspan="3">MASTER</td>
 </tr>
 <tr>
  <td>CHANNEL 2</td>
 </tr>
 <tr>
  <td>CHANNEL 3</td>
 </tr>
 <tr>
  <td colspan="2">KEYBOARD</td>
 </tr>
</table>

Each channel is laid out as a row of child components:

<table>
 <tr>
  <td>LFO</td>
  <td>Oscillator</td>
  <td>Filter</td>
  <td>ADSR</td>
  <td>Gain Stage</td>
 </tr>
</table>

Each child component is laid out as a row of control blocks where each block contains the controls for a particular function, for example oscillator frequency. 

<table>
  <tr>
   <td>HEADER</td>
  </tr>
  <tr>
   <td>BODY</td>
  </tr>
  <tr>
   <td>LABEL</td>
  </tr>
  <tr>
   <td>FOOTER</td>
  </tr>
</table>

`ComponentLayout` lays out a series of `ControlBlockLayout` objects for a given component and provides calculated bounds the consumer can use to resize its controls. Default and scaled sizes for the various sections and controls are provided by `Synth0nmsLookAndFeel`. Generally, the Header contains special controls like buttons, Body contains the core control like a rotary slider, Label contains human-readable labels and the footer contains other special controls like LFO modulation sliders.

## Planned features

- An additional ADSR envelope on the Master to shape the summed output before final gain staging.
- An effects chain on the Master to further shape the overall sound:
  - Delay
  - Reverb
  - Chorus
  - Tremelo
