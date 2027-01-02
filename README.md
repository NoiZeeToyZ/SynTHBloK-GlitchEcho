# GLITCH-ECHO

A free VCV Rack 2 module by **NoiZee ToyZ**, part of **[SynTHBloK](https://github.com/NoiZeeToyZ/SynTHBloK)**.

> **To use it, install SynTHBloK.** This repo shows the module's code, pictures and history. The module itself ships
> in SynTHBloK 2.4.4, the one free plugin with all 31 NoiZee ToyZ modules, so it never shows up twice in your rack.
> In VCV Rack: **Library**, search **SynTHBloK**, **Add**. Or download it from the [SynTHBloK releases](https://github.com/NoiZeeToyZ/SynTHBloK/releases).

<img src="images/GlitchEcho.png" height="380" alt="GLITCH-ECHO in VCV Rack">

Hold a pad and the sound stutters, reverses, drops in pitch or stops like tape, in time with your song. An echo follows it.

## First patch

1. Patch your mix or drums into **IN L** and **IN R**, and **L OUT** and **R OUT** to your mixer.
2. Patch a 1/16 clock into **CLOCK**. With no clock, it uses its own TEMPO.
3. Hold a pad. Let go to return to the clean sound.

## Pads

| Pad | What it does while held |
|---|---|
| **ROLL 1/16**, **ROLL 1/32** | Repeats a short slice. Hold both for 1/64. |
| **REVERSE** | Plays backwards |
| **PITCH DN** | Falls to the PITCH DN setting |
| **TAPE STOP** | Slows to a stop, like a tape machine |
| **GATE** | Chops the sound in time |
| **CRUSH** | Lowers the bits and sample rate. Works on top of the others. |
| **SWEEP** | Filter sweep. Works on top of the others. |

## Keys under the pads

| Key | What it does |
|---|---|
| **FREEZE** | Holds the echo |
| **AUTO** | Plays glitches by itself, now and then |
| **JAM** | Turns the grid controller on or off |

## The screen

The top shows the sound scrolling by, with each glitch in its pad's colour. Under it are three tabs. Click the arrows or scroll on a line to change it, and right-click a line for an exact value.

- **GLITCH:** AMOUNT, PITCH DN, GATE (speed of the chop), CRUSH BITS, CRUSH RATE and SWEEP (low-pass to the left, high-pass to the right)
- **AUTO:** on or off, CHANCE per bar, which pads it may play, FILLS ONLY (only the last bar of a phrase), PHRASE length and JAM MIDI
- **ECHO:** TIME, TYPE (12 types), FEEDBACK, TONE, MIX and TEMPO

## Jacks

| Jack | What it does |
|---|---|
| **ROLL 1/16** to **SWEEP** | A gate holds that pad |
| **CLOCK** | 1/16 notes |
| **RESET** | Back to the first step |
| **FREEZE** | A gate freezes the echo |
| **AUTO** | Adds up to 50% to AUTO's chance, 0 to 10 V |
| **GLITCH** | A trigger each time a glitch starts |
| **CLK OUT** | The clock it is following, or its own |
| **L OUT**, **R OUT** | Audio out |

## Using a controller

On a Maschine JAM, the top row of pads plays the eight pads here. The first two pads of row 2 are FREEZE and AUTO. Pick your ports, or another grid, in the right-click menu. The menu also sets which 1/16 steps AUTO may start on.

## In this repo

Module: **GLITCH-ECHO**. Code as in SynTHBloK 2.4.4:

- [`src/BoldFont.hpp`](src/BoldFont.hpp)
- [`src/Echo_dsp.hpp`](src/Echo_dsp.hpp)
- [`src/FxEditScreen.hpp`](src/FxEditScreen.hpp)
- [`src/FxTypes.hpp`](src/FxTypes.hpp)
- [`src/GlitchEcho_dsp.hpp`](src/GlitchEcho_dsp.hpp)
- [`src/GridController.hpp`](src/GridController.hpp)
- [`src/GridPort.hpp`](src/GridPort.hpp)
- [`src/GridProfiles.hpp`](src/GridProfiles.hpp)
- [`src/JackLed.hpp`](src/JackLed.hpp)
- [`src/JackRings.hpp`](src/JackRings.hpp)
- [`src/JamOwner.hpp`](src/JamOwner.hpp)
- [`src/KnobMemo.hpp`](src/KnobMemo.hpp)
- [`src/Matrix8_ui.hpp`](src/Matrix8_ui.hpp)
- [`src/NztGrayKnob.hpp`](src/NztGrayKnob.hpp)
- [`src/NztLook.hpp`](src/NztLook.hpp)
- [`src/NztSoftKey.hpp`](src/NztSoftKey.hpp)
- [`src/NztTitleFont.hpp`](src/NztTitleFont.hpp)
- [`src/OledUi.hpp`](src/OledUi.hpp)
- [`src/PolishTheme.hpp`](src/PolishTheme.hpp)
- [`src/SharedSlot.hpp`](src/SharedSlot.hpp)
- [`src/SongLink.hpp`](src/SongLink.hpp)
- [`src/SynTHBloKGlitchEcho.cpp`](src/SynTHBloKGlitchEcho.cpp)
- [`src/UserHold.hpp`](src/UserHold.hpp)
- [`src/plugin.hpp`](src/plugin.hpp)

To build it, build the whole plugin: [NoiZeeToyZ/SynTHBloK](https://github.com/NoiZeeToyZ/SynTHBloK) (`make`, `make dist`, `make install`).

## History

- [This repo's history](https://github.com/NoiZeeToyZ/SynTHBloK-GlitchEcho/commits): updates from SynTHBloK
- [Every change to `src/SynTHBloKGlitchEcho.cpp` in SynTHBloK](https://github.com/NoiZeeToyZ/SynTHBloK/commits/master/src/SynTHBloKGlitchEcho.cpp)
- [All SynTHBloK releases](https://github.com/NoiZeeToyZ/SynTHBloK/releases)

## Licence

GPL-3.0-or-later (see `LICENSE.txt`). The SynTHBloK and NoiZee ToyZ names and logos are not covered by the licence.

[NoiZee ToyZ on GitHub](https://github.com/NoiZeeToyZ) · [noizeetoyz.liquidnick.com](https://noizeetoyz.liquidnick.com)
