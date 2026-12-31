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
- These small parts are written new from what they do. The filter and the decimator (musicdsp.org, entries 38 and 124) and the square wave table
  for sample rates above 96 kHz (hackmeopen.com) came from places that name no licence. The fast cosine follows an answer on Stack Overflow,
  which is under CC BY-SA 4.0, a share-alike licence that this bundle avoids. The fast arctangent follows a comment that names no licence, but
  its mathematics are by Jim Shima, who placed them in the public domain. The unused wave forms and the fast logarithm are gone.
- The new cosine is one polynomial over the whole turn, fitted by us, and the new arctangent is written from [Shima's
  article](https://dspguru.com/dsp/tricks/fixed-point-atan2-with-self-normalization/) alone. The original's cosine is wrong for negative angles, where it
  can give more than 100 instead of -1 to 1, and ours isn't. That changes the sound when the pitch is shifted: the original then adds a low
  rumble that isn't in the input, and ours doesn't. Ours stays within about 3 dB of a build with exact cosine, sine and arctangent. We
  measured both channels from 20 Hz up in 36 settings per sample rate. At 176.4 and 192 kHz the rumble lies at 20 to 160 Hz and practically
  every setting with shifted pitch is affected (34 of 36), up to about 7 dB quieter than the original. At 44.1 to 96 kHz it is almost only at
  20 to 40 Hz, and 25 to 27 of the 36 settings have a band that is more than 1 dB off.
- The pitch shifter by Stephan M. Bernsee has its copyright and licence text back, which it asks for.
- The version in the plugin's description is 1.0.0. It was the names of the macros.
- A state with a value that isn't 0..1 is refused. The controller's text starts empty instead of with whatever was in memory.

## Changes to the pictures

The lettering in `background.png` and `version.png` was set in SynchroLET, Silom and Myriad Pro, which aren't free fonts. `wclap/lettering.py`
sets it new, with the same places, sizes and colours; nothing else in the pictures is changed. The title is in VT323 (Copyright 2011, The
VT323 Project Authors), the labels in Jersey 10 (Copyright 2023 The Soft Type Project Authors), the words around the Scale knob in Source Sans
3 (Copyright 2010-2020 Adobe), all under the SIL Open Font License 1.1. No font file is included. The design file, which contains parts of the old fonts, is removed from this branch.

## As in the original

- Bypass has no control in the editor, only in the host's list.
- A new sample rate or block size makes the whole process again, so the delay starts empty.
- A reset of the plugin doesn't empty the delay.
- It has a note input that does nothing.
