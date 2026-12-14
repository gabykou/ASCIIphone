# ASCIIphone

**A DIY typing instrument: every key you press plays a note.**

**ASCIIPHONE** is a musical instrument that combines expression through written word and expression through music by mapping the ASCII value of each letter to a pitch, allowing for writting text and music at the same time. Punctuation shapes the sound like musical phrasing, a foot pedal sustains notes into chords, and a touch bar changes the timbre. It runs in Max 9, with an optional Bela board for the hardware controls.

[Project website](https://sites.google.com/view/asciiphone/the-instrument)

Created for the IDMT module at Queen Mary University of London, 2026.

---

## How it works

Each character's ASCII code `c` is mapped to a frequency:

```
f(c) = k · 2^(c / N)
```

| Tuning | N (steps per octave) | k | Notes |
|---|---|---|---|
| Original | 16 | 6.58 | `a` = 440 Hz; upper and lower case are exactly two octaves apart |
| Performance | 12 | 1.022 | `g` = 392 Hz; many common letters fall in G Phrygian |

Letters and digits set the pitch. Special characters trigger gestures:

| Key | Gesture |
|---|---|
| `!` | Quick rise and fade, like an accent |
| `?` | Slower, smaller rise and fade, like a rising question |
| `.` | Quick fade to end a phrase |
| `,` and space | Slower fade, like a breath |
| `'` | Very slow fade, so contractions are not split |
| Enter | Fades out, then changes the timbre |
| Backspace / Delete | Mutes the sound of the erased letter |
| Arrow keys | Travel through the text history and replay it |

The exact envelope values for each character are in the comments of the Max patch IDMT_project_exp2.

## Timbres

- **Rect**: pulse wave
- **Saw**: sawtooth
- **FM**: 1:1 frequency modulation, with the index scaled by pitch

Enter switches the timbre.

## Hardware

- **Foot pedal**: Sustan control -> Enables the sustainNote.maxpat, making every note hold until release, causing words to build a chord letter by letter, instead of playing a monophonic melodic line.
- **Trill Bar**: Timbre control -> Touching or sliding higher on the trill bar makes the sound brighter, lower makes it duller.

Both hardware components are connected to a Bela Gem board and communicating with MAX through OSC. However, the physical components can be optional, since their actions are already embedded on Max. Having the components would make their use smoother, without needing to interrupt typing, but you can still get the effects only through Max.

## Max patches needed
In this repository you can find the process of making ASCIIphone. For the complete final version and instrument, the patches you need are:
- ASCIIphone_main.maxpat
- fmtone.maxpat
- sustainNote.maxpat
- history.js
- _main.pd (The main patch running on Bela)
- render.cpp (C++ wrapper to make Bela read input from the USB-A port, where the foot pedal is connected)


## AI assistance

Parts of the code were developed with help from Claude (Anthropic). I tested, adapted and integrated them. The instrument design, mapping, hardware, composition and performance are my own.
