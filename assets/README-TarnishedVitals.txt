Tarnished Vitals - v4 - Elden Ring 1.17, 1.17.1, 1.17.1 JP and 1.17.2 (PC)
==========================================================================

[EN]
Regeneration, maximum and infinite options for HP, FP and stamina, each with
its own settings in TarnishedVitals.ini.

One package for every supported game version: eldenring.exe 2.7.0.0 (1.17),
2.7.1.0 (1.17.1), 2.7.1.1 (1.17.1, Japanese executable) and 2.7.2.0 (1.17.2).
The DLL detects the version and finds what it needs in the game by itself.
Offline only, with Easy Anti-Cheat disabled. Works together with Tarnished
HUD or Adaptive Bar Scaling (they only change the bars).

Installation
The archive has a DLLs folder with TarnishedVitals.dll and
TarnishedVitals.ini. Keep the two together.
Tested in game: earlier versions. v4 (one DLL for every version, 1.17.2) was
checked offline only; Mod Engine 3, Mod Engine 2 and Elden Mod Loader are
not tested with it: the steps follow each loader's own setup. Each loader
also has to support your game version. Reports welcome.

Mod Organizer 2 (earlier versions tested)
- Needs Elden Ring support in MO2 that loads DLL mods from a mod's DLLs
  folder. Install the archive as a normal mod and enable it:
  <MO2>\mods\Tarnished Vitals\DLLs\TarnishedVitals.dll and TarnishedVitals.ini.
- The log is written to MO2's overwrite\DLLs.

Mod Engine 3 (not tested)
- Extract the archive next to your .me3 profile, for example into a
  TarnishedVitals folder: TarnishedVitals\DLLs\TarnishedVitals.dll (+ INI).
- Add it to the profile (path relative to the .me3 file), keeping your
  other entries:
    [[natives]]
    path = "TarnishedVitals/DLLs/TarnishedVitals.dll"
- Start the game with that profile.

Mod Engine 2 (not tested)
- Copy the DLLs folder into Mod Engine 2's mod folder:
  <Mod Engine 2>\mod\DLLs\TarnishedVitals.dll and TarnishedVitals.ini.
- In config_eldenring.toml, section [modengine], keeping DLLs you already
  load:
    external_dlls = [
      "mod\\DLLs\\TarnishedVitals.dll"
    ]
- Start the game with Mod Engine 2's launcher.

Elden Mod Loader (not tested)
- Elden Mod Loader goes in ELDEN RING\Game, next to eldenring.exe
  (dinput8.dll and mod_loader_config.ini), with a Game\mods folder.
- Copy the CONTENTS of DLLs (not the folder) into Game\mods:
  Game\mods\TarnishedVitals.dll and Game\mods\TarnishedVitals.ini.

Changing settings
- With NativeTweaks: change the values on the Tarnished Vitals page and press
  Save; they apply in game at once.
- After editing TarnishedVitals.ini by hand, restart the game.
- Turning Infinite on or off always needs a restart.
- An invalid value saved in NativeTweaks is rejected and the active settings
  stay; at game start it leaves the mod off. See TarnishedVitals.log.

[ES]
Opciones de regeneración, máximo e infinito para vida, PC y aguante, cada uno
con sus propios ajustes en TarnishedVitals.ini.

Un único paquete para todas las versiones compatibles: eldenring.exe 2.7.0.0
(1.17), 2.7.1.0 (1.17.1), 2.7.1.1 (1.17.1, ejecutable japonés) y 2.7.2.0
(1.17.2). La DLL detecta la versión y localiza por sí misma lo que necesita en
el juego.
Solo sin conexión y con Easy Anti-Cheat desactivado. Funciona junto con
Tarnished HUD o Adaptive Bar Scaling (esos solo cambian las barras).

Instalación
El archivo trae una carpeta DLLs con TarnishedVitals.dll y
TarnishedVitals.ini. Mantén los dos juntos.
Probado en el juego: versiones anteriores. La v4 (una DLL para todas las
versiones, 1.17.2) solo se ha comprobado sin el juego; Mod Engine 3, Mod
Engine 2 y Elden Mod Loader no están probados con ella: los pasos siguen la
configuración de cada cargador. Cada cargador tiene que ser compatible con tu
versión del juego. Se agradecen los informes.

Mod Organizer 2 (probadas versiones anteriores)
- Necesita el soporte de Elden Ring en MO2 que carga las DLL de la carpeta
  DLLs de un mod. Instala el archivo como un mod normal y actívalo:
  <MO2>\mods\Tarnished Vitals\DLLs\TarnishedVitals.dll y TarnishedVitals.ini.
- El log se escribe en overwrite\DLLs de MO2.

Mod Engine 3 (sin probar)
- Descomprime el archivo junto a tu perfil .me3, por ejemplo en una carpeta
  TarnishedVitals: TarnishedVitals\DLLs\TarnishedVitals.dll (+ INI).
- Añádelo al perfil (ruta relativa al archivo .me3), sin quitar lo demás:
    [[natives]]
    path = "TarnishedVitals/DLLs/TarnishedVitals.dll"
- Inicia el juego con ese perfil.

Mod Engine 2 (sin probar)
- Copia la carpeta DLLs en la carpeta mod de Mod Engine 2:
  <Mod Engine 2>\mod\DLLs\TarnishedVitals.dll y TarnishedVitals.ini.
- En config_eldenring.toml, sección [modengine], conservando las DLL que ya
  cargues:
    external_dlls = [
      "mod\\DLLs\\TarnishedVitals.dll"
    ]
- Inicia el juego con el lanzador de Mod Engine 2.

Elden Mod Loader (sin probar)
- Elden Mod Loader va en ELDEN RING\Game, junto a eldenring.exe (dinput8.dll
  y mod_loader_config.ini), con una carpeta Game\mods.
- Copia el CONTENIDO de DLLs (no la carpeta) en Game\mods:
  Game\mods\TarnishedVitals.dll y Game\mods\TarnishedVitals.ini.

Cambiar los ajustes
- Con NativeTweaks: cambia los valores en la página de Tarnished Vitals y pulsa
  Guardar; se aplican en el juego al momento.
- Si editas TarnishedVitals.ini a mano, reinicia el juego.
- Activar o desactivar Infinite siempre requiere reiniciar.
- Un valor no válido guardado en NativeTweaks se rechaza y se mantienen los
  ajustes activos; al iniciar el juego deja el mod apagado. Mira TarnishedVitals.log.
