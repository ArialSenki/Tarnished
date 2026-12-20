# Tarnished HUD build 5 and Tarnished Vitals v4

[HUD download](https://github.com/ArialSenki/Tarnished/releases/tag/hud-build5) · [Vitals download](https://github.com/ArialSenki/Tarnished/releases/tag/vitals-4) · [Current versions](https://github.com/ArialSenki/Tarnished)

These two builds share a source tree. I’ve kept the player files as they were released. The public source covers the two Tarnished mods, with the original settings and player guides under `assets/`.

- **[HUD](assets/README-TarnishedHUD.txt)** changes the width of the health, FP and stamina bars. This build applies the layout in memory.
- **[Vitals](assets/README-TarnishedVitals.txt)** changes the resource values and regeneration settings. You can use either mod independently.

Both downloads cover Elden Ring `2.7.0.0`, `2.7.1.0`, `2.7.1.1` and `2.7.2.0` on Windows. Play offline. Each ZIP contains its DLL and INI.

## Build and check

Run `build.cmd` on Windows with the Visual Studio 2022 C++ build tools. It puts the two DLLs and `BarModsAudit.exe` in `out/`. To check a supported local executable without launching the game, pass its path to `BarModsAudit.exe`. No game files are included.

I matched the ZIPs against the original release records and checked the build against the four executables above. A fresh MSVC build produces different binary hashes. Use the original release downloads to reproduce the installed files precisely.

[License](LICENSE) · [Tarnished HUD on Nexus](https://www.nexusmods.com/eldenring/mods/11123) · [Tarnished Vitals on Nexus](https://www.nexusmods.com/eldenring/mods/11105)
