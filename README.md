# Tarnished HUD & Tarnished Vitals

[Release history](HISTORY.md) · [Changes](CHANGELOG.md) · [Build](#build) · [Get help](https://github.com/ArialSenki/Tarnished/issues)

Two independent Elden Ring mods. **HUD** changes how long the bars look. **Vitals** changes the values behind them. For example, shorten the blue bar with HUD or increase your maximum FP with Vitals.

| Mod | Download | Guide and settings |
| --- | --- | --- |
| [Tarnished HUD · build 7](https://github.com/ArialSenki/Tarnished/releases/tag/hud-build7) | **[ZIP](https://github.com/ArialSenki/Tarnished/releases/download/hud-build7/TarnishedHUD-build7.zip)** · [Nexus](https://www.nexusmods.com/eldenring/mods/11123?tab=files) | [Guide](assets/README-TarnishedHUD.txt) · [HUD INI](assets/TarnishedHUD.ini) |
| [Tarnished Vitals · v6](https://github.com/ArialSenki/Tarnished/releases/tag/vitals-6) | **[ZIP](https://github.com/ArialSenki/Tarnished/releases/download/vitals-6/TarnishedVitals-v6.zip)** · [Nexus](https://www.nexusmods.com/eldenring/mods/11105?tab=files) | [Guide](assets/README-TarnishedVitals.txt) · [Vitals INI](assets/TarnishedVitals.ini) |

**Offline only, with Easy Anti-Cheat disabled.** Both mods support Elden Ring on PC, versions 1.17, 1.17.1 and 1.17.2, including the Japanese executables for the last two. They have separate releases, so check the name as well as the version.

## Install and configure

1. Back up your saves and INIs. Install each ZIP separately in MO2 with Elden Ring DLL support. Keep the matching DLL and INI together under `DLLs`. For other loaders, open the guide for that mod.
2. For a shorter FP bar, set `FPWidth=0.75` under `[BarSize]` in `TarnishedHUD.ini`. Your FP stays the same.
3. For more stamina, set `ModifyMaximum=1` and `MaximumMultiplier=1.20` under `[Stamina]` in `TarnishedVitals.ini`. Check the other options in the INI before loading a save.
4. You can use HUD and Vitals together. Choose **either HUD or Adaptive Bar Scaling** because both change the same bars. Vitals works with either one.

To remove a mod, close the game and disable its entry or remove its own DLL and INI. Keep your backups. For help, tell me which of the two you use, its version, the game build, your loader and the options you changed.

## Looking for an older file?

I’ve kept [Tarnished HUD builds 1–4](https://www.nexusmods.com/eldenring/mods/11123?tab=files) on Nexus only. Those downloads include modified Elden Ring menu files (`.gfx`). I haven’t confirmed permission to redistribute the game’s original interface assets on GitHub. From build 5 onward, HUD makes its changes in memory.

Two Vitals downloads share the number `2`. Check the [file numbers and game versions](HISTORY.md#early-vitals-files) before choosing one.

## Build

Windows x64 with the Visual Studio 2022 Build Tools (C++):

```
build.cmd
```

That produces `out\TarnishedHUD.dll`, `out\TarnishedVitals.dll` and `out\BarModsAudit.exe`. `package.ps1` builds the download zips into `release\`.

`BarModsAudit.exe <eldenring.exe>...` checks, without running the game, that each executable passes the same version, pattern and RTTI checks the HUD DLL uses.

## Layout

- [`src/TarnishedVitals.c`](src/TarnishedVitals.c) builds **Tarnished HUD**. The [layout patch](src/gfx_patch.h) runs in memory while the game loads its HUD.
- [`src/vitals/TarnishedVitals.c`](src/vitals/TarnishedVitals.c) builds **Tarnished Vitals**.
- [`src/audit.c`](src/audit.c) builds the offline check.
- [`assets/`](assets) contains the INI and README for each mod.

No game files are included.

## License

[MIT](LICENSE). Elden Ring is a trademark of FromSoftware / Bandai Namco. These are fan-made mods, not affiliated with them.
