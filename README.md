# adLAkaiLPD8 v1.0.0

A lightweight, portable Windows editor for the original Akai LPD8, by adLAudioLab. Independent project, not affiliated with Akai Professional.

[**Download latest version — Windows x64**](https://github.com/adLAudioLab/adLAkaiLPD8/releases/latest)

## Features

- Native Win32 / WinMM, C++17; no JUCE or Qt dependencies.
- Hardware preset reading, editing and verified writing.
- Manual preset import, export, backup and restore.
- White and Black themes; resizable interface.
- Factory Reset loads local defaults; explicit Write is required to send them.
- Four hardware program slots, pad Note/CC/PC and Momentary/Toggle settings, knob CC and Low/High ranges.
- Native `.lpd8` and raw `.syx` preset support.
- Factory default provenance is not independently certified by Akai.
- Backup/restore all programs; a failed restore may leave earlier slots written.

## Build (Windows x64)

Requires CMake 3.20+ and Visual Studio C++ tools with the Windows SDK.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --parallel 8
.\build\Release\adLAkaiLPD8.exe
```

The Release executable embeds its icon and logo and uses the static MSVC runtime. No installer is required.

## Usage

Connect the controller, read its preset, edit the desired assignments and click Write. Save or back up important presets before changing hardware settings. Close other MIDI applications if they prevent access to the controller.

## Screenshot

![adLAkaiLPD8 interface](screenshot.png)

## Licensing

Copyright (c) 2026 adLAudioLab. This application is licensed under the GNU Affero General Public License, version 3 (AGPL-3.0-only). See `LICENSE`. Retain all applicable upstream notices when redistributing.

The LPD8 protocol work is based on Charles Flèche's LPD8 Editor (MIT). Its copyright and license are retained in `LICENSE-upstream.md`; see also `SYSEX.md`.
