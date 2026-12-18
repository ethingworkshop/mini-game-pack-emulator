# Mini Game Pack Workshop Repository

- Students start with the [README](README.md). Read the [Mini Game Pack skill](skills/mini-game-pack/SKILL.md) when helping students install tools, build images, or flash the device. Write workshop documentation in Korean.
- Board wiring and button assignments are defined in the [target configuration](components/retro-go/targets/mini-game-pack/config.h). Edit `RG_GAMEPAD_GB_MAP` to customize the four physical buttons and chords for Game Boy gameplay. The Retro-Go menu mapping is handled in [rg_input.c](components/retro-go/rg_input.c). Check the physical wiring before changing GPIO assignments.
- In an ESP-IDF v5.3.6 terminal, run `python tools/workshop.py doctor`, then `python tools/workshop.py build "path/to/game.gb"`. The image contains the launcher, `retro-core`, and one ROM. [Installation and flashing instructions](README.md#내-게임을-게임기에-넣기)
- Flash only the specified device using its USB port. `python tools/workshop.py flash <image> --port <port>` writes the full workshop image to address `0x0` on the ESP32-S3 and overwrites the existing game, save data, and settings.
- After changing the firmware, use the test ROM to check the display, all four directions, and the A/B, Start, Select, and menu chords. Record build and physical device verification results separately. [Board test checklist](prepare.md#보드별-시험표)
