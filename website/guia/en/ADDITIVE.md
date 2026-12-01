## O que é
ADDITIVE builds sound by adding up 64 sine waves, each at a different frequency. These sines are called partials, and together they make the tone. Instead of starting from a rich sound and cutting it down, as a filter does, here you decide how strong each partial is. This is how you get to organs, bells, vibraphones and pads.

## Como pensar nele
The four central knobs shape the whole spectrum at once, so you never have to touch 64 controls. TILT sets the brightness, ODD balances even and odd partials, STRCH detunes the partials from one another so the sound turns to metal or glass, and COMB carves notches into the spectrum. All of them accept modulation: an envelope on TILT makes each note open up in brightness at the attack, like an acoustic instrument.

## Controles
- FREQ: the fundamental, from 8 to 8000 Hz.
- FINE: fine tuning, up to a semitone either way.
- TILT: brightness. To the left, only the low partials sound and the tone is dark; to the right, all of them sound strongly.
- ODD: the balance between partials. In the middle, the full series; to the right, only the odd ones, with the hollow sound of a clarinet; to the left, only the even ones, more nasal.
- STRCH: stretches or squeezes the spacing between partials. In the middle the sound is in tune; towards either side it becomes a bell, metal, or something hard to name.
- COMB: carves regular notches into the spectrum, like a comb filter. At zero nothing changes.
- FM: how much the signal on the FM input moves the pitch.
- DRIFT: lets each partial detune and breathe a little, slowly. At zero the sound is completely stable.
- TENS: the tension on the bundle of partials. Each of the 64 partials is a fibre with its own strength; under tension the fibres break one by one, sometimes in avalanches, and the tone empties out. The break is permanent, until a pulse at RST.
Inputs: 1V/O for pitch, TILT and STRCH to modulate those two controls, and FM.
The TENS input adds tension by CV, RST restores the bundle, the RSG output pulses on each broken fibre, and INT tells how much of the bundle is still intact.

## Experimente
1. Connect OUT to a MIXER input with TILT in the middle. You hear a soft note.
2. Raise TILT to about three quarters and move STRCH slowly to the right. The pitched note turns into a bell.
3. Bring STRCH back to the middle and move ODD from side to side. Hear the tone go from nasal to hollow.
4. Connect the ENV output of an ENVELOPE to the TILT input, and the CLK output of CLOCK to the GATE input of the ENVELOPE. On each pulse the sound starts bright and darkens, like a plucked string.
