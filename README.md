# Tarnished HUD and Tarnished Vitals

[Release history / Historial](HISTORY.md)

| Which mod do I need? | Guide | Settings |
| --- | --- | --- |
| I want shorter bars with the same stats. | [HUD](assets/README-TarnishedHUD.txt) | [HUD INI](assets/TarnishedHUD.ini) |
| I want more stamina or faster recovery. | [Vitals](assets/README-TarnishedVitals.txt) | [Vitals INI](assets/TarnishedVitals.ini) |

**¿Cuál descargo?** HUD cambia el tamaño de las barras. Vitals cambia los valores y la regeneración. Cada uno tiene su propio ZIP. Juega sin conexión y con Easy Anti-Cheat desactivado.

**Tarnished HUD build 7** · [Download ZIP](https://github.com/ArialSenki/Tarnished/releases/download/hud-build7/TarnishedHUD-build7.zip) · [Source](https://github.com/ArialSenki/Tarnished/tree/hud-build7) · [Release notes](https://github.com/ArialSenki/Tarnished/releases/tag/hud-build7) · [Nexus Mods](https://www.nexusmods.com/eldenring/mods/11123?tab=files)

**Tarnished Vitals v6** · [Download ZIP](https://github.com/ArialSenki/Tarnished/releases/download/vitals-6/TarnishedVitals-v6.zip) · [Source](https://github.com/ArialSenki/Tarnished/tree/vitals-6) · [Release notes](https://github.com/ArialSenki/Tarnished/releases/tag/vitals-6) · [Nexus Mods](https://www.nexusmods.com/eldenring/mods/11105?tab=files)

Two Elden Ring mods, both offline only with Easy Anti-Cheat disabled.

- **Tarnished HUD** sets the visual width of the HP, FP and stamina bars independently. It never changes your real values. [Nexus page](https://www.nexusmods.com/eldenring/mods/11123)
- **Tarnished Vitals** customizes health, FP and stamina through an INI file: maximum values and regeneration. [Nexus page](https://www.nexusmods.com/eldenring/mods/11105)

Both support Elden Ring 1.17, 1.17.1 and 1.17.2, including the Japanese executables, with one DLL.

## Changelog

The mods have separate version numbers. See [CHANGELOG.md](CHANGELOG.md) for the history of both mods. Each ZIP includes its own installation guide.

## Build

Windows x64 with the Visual Studio 2022 Build Tools (C++):

```
build.cmd
```

That produces `out\TarnishedHUD.dll`, `out\TarnishedVitals.dll` and `out\BarModsAudit.exe`. `package.ps1` builds the download zips into `release\`.

`BarModsAudit.exe <eldenring.exe>...` checks, without running the game, that each executable passes the same version, pattern and RTTI checks the HUD DLL uses.

## Layout

| Path | What it is |
|---|---|
| `src/TarnishedVitals.c` | Tarnished HUD |
| `src/gfx_patch.h` | The bar layout, applied in memory while the game loads its HUD |
| `src/vitals/TarnishedVitals.c` | Tarnished Vitals |
| `src/audit.c` | The offline audit tool |
| `assets/` | The INI and README of each mod |

No game files are included.

## License

[MIT](LICENSE). Elden Ring is a trademark of FromSoftware / Bandai Namco. These are fan-made mods, not affiliated with them.
