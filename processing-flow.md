
## 1. The High-Level Order of Events

- AudioProcessor::processBlock is called by the audio host/driver for every audio buffer chunk.
- Inside processBlock, you clear or prepare your main audio buffer and call Synthesiser::renderNextBlock.
- Internally, JUCE iterates through all active voices and calls SynthesiserVoice::renderNextBlock for each one, accumulating their audio into the buffer.

`Synthesiser::processBlock` reads parameters once per block and only propagates changed parameter groups to voices. Channel gain, waveform blend, detune, filter cutoff and resonance, and LFO modulation depths ramp over 10 ms while a voice is sounding. A newly started idle voice uses the latest targets immediately. Oscillator frequency uses its existing per-sample smoothing. Discrete waveform, filter-mode, and channel-enable changes are not smoothed.

## 2. Voice-Level vs. Processor-Level (Where DSP Utilities Belong)

Not all of your DSP utilities belong inside the voice. Dividing them correctly prevents CPU waste and structural bugs:

- Voice-Level (Inside SynthesiserVoice::renderNextBlock):
  - Oscillator (Generates the raw polyphonic sound)
  - Modulation Envelope (Modulates pitch or filter cutoff per note)
  - Filter (Shapes the tone per note)
  - Amplitude Envelope (ADSR) (Shapes the volume per note)
  - Voice Gain (Scales individual voice volume to prevent summing distortion)

- Audio Processor Level (Inside AudioProcessor::processBlock, after synth.renderNextBlock):

  - Delay / Reverb (Circular Buffer): These are almost always global effects applied to the sum of all voices. If you put delay/reverb inside a voice, the effect tail will cut off abruptly the moment that specific voice steals or turns off. Putting it globally creates a shared acoustic space for all notes.
  - Master Fader & RMS Levels: Must be at the processor level because they measure and control the final mixed output of the entire synth before it goes to the speakers.

## 3. Correct Intra-Voice DSP Order

The correct sample-by-sample or block-by-block processing order inside a voice is:
1. Modulation Envelope (and LFOs):Why first? Calculate your control values first. The modulation envelope output is needed to modulate parameters (like filter cutoff frequency or oscillator pitch) for the current sample block.
2. Oscillator:Generate the raw audio samples (saw, square, sine, etc.), factoring in any pitch modulation.
3. Filter:Pass the raw oscillator signal through the filter. The channel's bipolar LFO modulates cutoff by up to +/- 4 octaves and resonance by up to +/- 1 around their knob values, scaled independently by each modulation depth (0..1). Cutoff is clamped to 20 Hz..49% of the sample rate and resonance to 0..0.99. Zero depth leaves that parameter unchanged; filter type None bypasses filtering regardless of modulation.
4. Amplitude Envelope (ADSR):Multiply the filtered audio signal by the current value of the ADSR envelope.Note: Once the ADSR reaches its idle state (fully released), your voice should call clearCurrentNote() so JUCE knows the voice is free to be reallocated.
5. Voice Gain Stage:Apply a small scaling factor (e.g., dividing by $\sqrt{\text{maxVoices}}$ or a fixed safe gain like $0.2$) so that playing chords doesn't instantly clip the master output.
 

Summary of the Final Audio Pipeline

AudioProcessor::processBlock()
├── 1. synth.renderNextBlock() (Loops through active voices)
│    └── SynthesiserVoice::renderNextBlock() [Per Voice]
│         ├── Mod Envelope calculation
│         ├── Oscillator generation
│         ├── Filter (modulated by Mod Env)
│         ├── Amplitude Envelope (ADSR) application
│         └── Voice Gain scaling
├── 2. Global Delay / Reverb (Processes the summed mix buffer)
└── 3. Master Fader & RMS Level Metering