# Tarnished HUD y Tarnished Vitals

[English](README.md) · [Historial](HISTORY.md) · [Cambios](CHANGELOG.md) · [Soporte](https://github.com/ArialSenki/Tarnished/issues)

Elige **HUD** para cambiar la longitud de las barras y **Vitals** para ajustar los valores y la regeneración. Son dos mods independientes para Elden Ring y cada uno tiene sus propias versiones.

| Mod | Descarga | Guía y ajustes |
| --- | --- | --- |
| [Tarnished HUD · build 7](https://github.com/ArialSenki/Tarnished/releases/tag/hud-build7) | **[ZIP](https://github.com/ArialSenki/Tarnished/releases/download/hud-build7/TarnishedHUD-build7.zip)** · [Nexus](https://www.nexusmods.com/eldenring/mods/11123?tab=files) | [Guía](assets/README-TarnishedHUD.txt) · [INI](assets/TarnishedHUD.ini) |
| [Tarnished Vitals · v6](https://github.com/ArialSenki/Tarnished/releases/tag/vitals-6) | **[ZIP](https://github.com/ArialSenki/Tarnished/releases/download/vitals-6/TarnishedVitals-v6.zip)** · [Nexus](https://www.nexusmods.com/eldenring/mods/11105?tab=files) | [Guía](assets/README-TarnishedVitals.txt) · [INI](assets/TarnishedVitals.ini) |

**Solo sin conexión y con Easy Anti-Cheat desactivado.** Para PC con Elden Ring 1.17, 1.17.1 y 1.17.2. Se incluyen las versiones japonesas de 1.17.1 y 1.17.2. Las guías indican en qué versiones se hicieron pruebas dentro del juego.

## Instalación y ejemplos

1. Guarda una copia de tu partida y de los INI. Instala cada ZIP por separado con MO2 y soporte para DLL de Elden Ring. Mantén juntos la DLL y el INI de cada mod en `DLLs`.
2. Para acortar la barra azul sin cambiar tus PC, usa `FPWidth=0.75` en `[BarSize]` de `TarnishedHUD.ini`.
3. Para aumentar la resistencia máxima, usa `ModifyMaximum=1` y `MaximumMultiplier=1.20` en `[Stamina]` de `TarnishedVitals.ini`. Revisa los demás ajustes del INI antes de cargar tu partida.
4. Puedes combinar HUD con Vitals. Elige entre **HUD y Adaptive Bar Scaling** porque los dos modifican las mismas barras. Vitals funciona con cualquiera de ellos.

Para desinstalar uno, cierra el juego y desactívalo en tu gestor o retira su DLL y su INI. Conserva las copias de seguridad. Si necesitas ayuda, indica qué mod usas, la versión, el juego, el cargador y qué valores cambiaste.

[Compilación](README.md#build) · [Organización del código](README.md#layout) · [Licencia](README.md#license)
