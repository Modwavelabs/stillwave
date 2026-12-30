STILLWAVE 1.0 • Custom firmware for the M-VAVE FM-1
====================================================
A self-playing, offline lo-fi and ambient music radio.

INSTALLATION
1. Back up your FM-1 and any important patches/settings in M-Flasher.
2. Use a reliable USB data cable, keep the device powered and confirm
   Device Info shows your expected chip (0xB36014, UC25HQ80).
3. Open Stillwave-1.0.fwsc in M-Flasher and follow its firmware-flashing
   prompts. Do not disconnect or switch off while it is writing.
4. Restart if the flasher asks. Stillwave begins playing automatically.
5. If needed, restore factory V15 with M-Flasher. See the community recovery
   guide: https://fm1-dev.github.io/wiki/Recovery.html

CONTROLS
PRESETS: select one of 14 stations (each has its own looping animated scene).
PLAY: pause/resume. EDIT: next generated track. REC: repeat current track.
MASTER: volume. HOME: home display/radio controls, ENV: mix, GLO: room.
K1-K4: page controls (home: swing, dust, tempo, mood).
The home knobs are shown temporarily while turning them.
SAVE: store settings. Hold SAVE to restore the current station's defaults.
OCT-/OCT+: play along on the keyboard and change octave.
Hold most buttons for a help card.
Press and hold both OCT buttons for five seconds to enter update/download mode.

STATIONS
Lo-fi: Study, Rainy Window, Jazz Cafe, Late Bus, Sunday, Vinyl Dust,
Tokyo Night, Old Tape and Rooftop.
Ambient: Snow Day, Library, Midnight Tea, Sleepy Cat and Golden Hour.
The ambient stations use long, soft envelopes, more reverb and no drums
by default. Music is composed live, not streamed or played from recordings.
Visuals are original live pixel animations at about eight frames per second,
not stored video clips. The home screen rotates gentle encouragement.

VALIDATION
Compiled for the FM-1 using the actual JieLi pi32v2 toolchain and verified
against the pinned SDK file checksums. A 601 KiB .fwsc package was produced.
Memory and register access checks passed. Simulated firmware update staging
and loader tests passed, including app-region verification and flash bounds.
Both flash IDs (0x856014 and 0xB36014) are accepted by the base's flash policy;
new-chip update handshake test passed. Tested in the fm1-base host
simulator: 14-station selection, audible ambient mode, frame differences,
control screens, pause, saved settings and reboot. The developer subsequently tested Stillwave 1.0 on a physical FM-1 with the
newer UC25HQ80 flash chip (0xB36014), and confirmed successful installation,
operation and flashing another firmware afterward. The original flash chip
is supported by the build but has not been physically tested by the developer.

PROVENANCE AND SOURCE
Direct base: LOFI RADIO by ashtonwallen
https://github.com/ashtonwallen/fm1-firmware/tree/main/lofi-radio
Commit 713892d9c2e13a34da2b5a3a9009928c787b4caa
Built on AMB-1 by Charles Vestal, listed on The Firmware Hub:
https://thefirmwarehub.com/firmware/amb/
fm1-base commit 3ae2a65ddd02e15bf9ce925b5a7136d5d207ee25
felucca-bsp commit f878800967e66e721dfbc9a4f5fe1835772ae8fc
MPL-2.0 source and notices are provided in Stillwave-source.zip.
Independent community firmware, not affiliated with M-VAVE.
Firmware SHA-256: 18bb6b3625b08f94bb71b1b3fc1bfc16ffaee8911d6e72dfd041a262dedd8636
