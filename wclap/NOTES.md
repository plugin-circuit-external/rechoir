# Rechoir

A WCLAP port of [Rechoir](https://github.com/igorski/rechoir) 1.0.0 by Igor Zinken (MIT). It is not an official build.

Build: `scripts/build-port.sh ../rechoir` in `circuit-forge`. That fetches version 3.8.0 of Steinberg's SDK with VSTGUI, the first one under the
MIT licence. The original's `setup.sh` isn't used. How the plugin runs in the page is in `docs/vst3.md` there.

VST is a registered trademark of Steinberg Media Technologies GmbH.

## Changes to the sources

- The mix buffers are made in `setupProcessing`, not in `process` whenever the size of a block changes.
- With a delay time of 0, or one longer than the delay buffer at slow tempos, one value past the end of that buffer was read.
- The wave table that switches the pitch shifters was read past its end when its oscillator had counted to exactly the sample rate.
- At sample rates below 40 kHz the filter's range goes above half of it, where it isn't stable. There it stops just below.
- Denormal numbers in the reverb become 0, as `undenormalise` was meant to do: WebAssembly can't switch them off, and they are slow on Intel.
- These small parts are written new from what they do, because they came from places without a licence: the filter and the decimator (musicdsp.org,
  entries 38 and 124), the square wave table for sample rates above 96 kHz (hackmeopen.com), and the fast cosine and arctangent. The unused
  wave forms and the fast logarithm are gone.
- The pitch shifter by Stephan M. Bernsee has its copyright and licence text back, which it asks for.
- The version in the plugin's description is 1.0.0. It was the names of the macros.
- A state with a value that isn't 0..1 is refused. The controller's text starts empty instead of with whatever was in memory.

## Changes to the pictures

The lettering in `background.png` and `version.png` was set in SynchroLET, Silom and Myriad Pro, which aren't free fonts. `wclap/lettering.py`
sets it new, with the same places, sizes and colours; nothing else in the pictures is changed. The title is in VT323 (Copyright 2011, The
VT323 Project Authors), the labels in Jersey 10 (Copyright 2023 The Soft Type Project Authors), the words around the Scale knob in Source Sans
3 (Copyright 2010-2020 Adobe), all under the SIL Open Font License 1.1. No font file is included. The design file, which contains parts of the old fonts, is removed from this branch.

## As in the original

- The pitch shifter's fast cosine is wrong for negative angles, where it can give more than 100 instead of -1 to 1. It's part of the sound, so
  the new version does the same.
- Bypass has no control in the editor, only in the host's list.
- A new sample rate or block size makes the whole process again, so the delay starts empty.
- It has a note input that does nothing.
