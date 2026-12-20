Devil May Cry 1: PSP Edition Recomp

An independent, non-profit fan recompilation and homebrew port bringing the classic 2001 action gameplay of Devil May Cry to the PlayStation Portable (PSP) and PPSSPP.
Disclaimer: This is a non-commercial community preservation and homebrew project. No copyrighted game assets, ISOs, or original binaries are included in this repository. Users must provide their own legally obtained copy of the original game to extract required assets locally.

Current Status (Alpha)

• [x] Core player movement and camera controls
• [x] Force Edge basic combo chain, High Time, and Stinger
• [x] Dodge roll and jump physics
• [x] Weapon switching foundation
• [x] Pre-Mission 1 environment test build
• [ ] Full enemy AI and boss encounters
• [ ] Complete audio/SFX pipeline optimization
• [ ] Full story campaign progression

Target Platforms

• Emulation: PPSSPP (Android, Windows, Linux, iOS) — Recommended for current Alpha testing
• Real Hardware: PSP-2000 / PSP-3000 / PSP Go (In active optimization)

Media & Progress

• Latest Trailer: Watch on YouTube
• Support Development: Ko-fi Page

Building from Source


Prerequisites

• PSPSDK (pspdev toolchain)
• make and cmake
• Standard C/C++ build tools

Build Steps

1. Clone this repository.
2. Place your extracted game assets into the /assets directory.
3. Compile the project using make clean && make.
4. Package the output into an .ISO or .PBP using the included build script.

Contributing & Feedback

Bug reports, performance logs on real PSP models, and PRs for PSPSDK optimization are welcome. Please open an Issue with your device model, firmware/emulator version, and reproduction steps.
