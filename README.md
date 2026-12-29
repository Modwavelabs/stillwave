# Stillwave

**A little peace in your pocket.**

Stillwave turns the M-VAVE FM-1 into an offline, self-playing lo-fi and ambient radio. It generates music in real time, with cozy animated pixel-art scenes and simple controls. No streaming, Wi-Fi, subscriptions or prerecorded songs.

![Stillwave — actual in-firmware Study scene](docs/img/screen-radio.png)

## Download
Get **[Stillwave 1.0](https://github.com/Modwavelabs/stillwave/releases/tag/v1.0.0)**. Download the `Stillwave-1.0.fwsc` file for M-Flasher, and keep a backup of your original firmware and settings.

- 14 unique radio stations, from Study and Jazz Cafe to Snow Day and Golden Hour.
- Live-generated lo-fi grooves, keys, bass, melodies and vinyl texture.
- Five softer, beatless ambient stations.
- Play along using the keyboard, adjust the mix and save your favorite settings.
- Animated scenes, gentle messages and completely offline playback.

## Controls
| Control | Action |
|---|---|
| Presets | Select station |
| Play | Pause / resume |
| Edit | Next generated track |
| Rec | Repeat track |
| Master | Volume |
| Home / Env / Glo | Radio / mix / room settings |
| K1–K4 | Adjust current page |
| Save | Save settings; hold to reset current station |
| Oct− / Oct+ | Keyboard octave; hold both for 5 seconds for update mode |

## Installation
Use [M-Flasher](https://jvitkauskas.github.io/m-apps/flasher/) and follow its [installation guide](https://jvitkauskas.github.io/m-apps/flasher/guide/). Back up the device before flashing, use a reliable data cable, and do not disconnect during the write. This package is for the **FM-1**, not the SMK-37. The build recognizes the original and newer FM-1 flash chips (0x856014 and 0xB36014). Hardware testing was on the developer's newer FM-1; the older chip is supported by the build but not physically tested by the developer.

## Source and credits
Stillwave is a custom fork of [LOFI RADIO by ashtonwallen](https://github.com/ashtonwallen/fm1-firmware/tree/main/lofi-radio), based on AMB-1 by Charles Vestal, fm1-base, and felucca-bsp / Felucca by Leo Kuroshita. The original notices are preserved. The application source is here; the release includes the full corresponding source archive, pinned platform source and build instructions. See [LICENSE](LICENSE), [LICENSING.md](LICENSING.md), and [README-STILLWAVE.txt](README-STILLWAVE.txt).

Stillwave is independent community firmware, not affiliated with M-VAVE. Released by Modwave Labs under MPL-2.0 with original upstream and third-party notices retained.
