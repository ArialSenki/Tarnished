Tarnished HUD - build 5 - Elden Ring 1.17, 1.17.1, 1.17.1 JP and 1.17.2 (PC)
============================================================================

[EN]
Lets you set the visual width of the HP, FP and stamina bars independently.
Visual only: it never changes your real HP, FP or stamina.

One package for every supported game version: eldenring.exe 2.7.0.0 (1.17),
2.7.1.0 (1.17.1), 2.7.1.1 (1.17.1, Japanese executable) and 2.7.2.0 (1.17.2).
The DLL detects the version and finds what it needs in the game by itself.
No menu files: the bar layout (the HUD part that lets the bars grow) is
applied in memory while the game loads it, so loaders that only load DLLs
work too. Offline only, with Easy Anti-Cheat disabled.

Installation
The archive has a DLLs folder with TarnishedHUD.dll and TarnishedHUD.ini.
Keep the two together. Do not load Adaptive Bar Scaling at the same time:
both change the same bars. If you had build 4 or older, remove its
mod\menu\01_000_fe.gfx (keeping it does no harm).
Tested in game: earlier builds with Mod Organizer 2. Build 5 (1.17.2 and
the in-memory layout) was checked offline only, and Mod Engine 3, Mod Engine
2 and Elden Mod Loader are not tested: the steps follow each loader's own
setup. Each loader also has to support your game version. Reports welcome.

Mod Organizer 2 (earlier builds tested)
- Needs Elden Ring support in MO2 that loads DLL mods from a mod's DLLs
  folder. Install the archive as a normal mod and enable it:
  <MO2>\mods\Tarnished HUD\DLLs\TarnishedHUD.dll and TarnishedHUD.ini.
- The log (TarnishedHUD.log) is written to MO2's overwrite\DLLs.

Mod Engine 3 (not tested)
- Extract the archive next to your .me3 profile, for example into a
  TarnishedHUD folder: TarnishedHUD\DLLs\TarnishedHUD.dll (+ INI).
- Add it to the profile (path relative to the .me3 file), keeping your
  other entries:
    [[natives]]
    path = "TarnishedHUD/DLLs/TarnishedHUD.dll"
- Start the game with that profile.

Mod Engine 2 (not tested)
- Copy the DLLs folder into Mod Engine 2's mod folder:
  <Mod Engine 2>\mod\DLLs\TarnishedHUD.dll and TarnishedHUD.ini.
- In config_eldenring.toml, section [modengine], keeping DLLs you already
  load:
    external_dlls = [
      "mod\\DLLs\\TarnishedHUD.dll"
    ]
- Start the game with Mod Engine 2's launcher.

Elden Mod Loader (not tested)
- Elden Mod Loader goes in ELDEN RING\Game, next to eldenring.exe
  (dinput8.dll and mod_loader_config.ini), with a Game\mods folder.
- Copy the CONTENTS of DLLs (not the folder) into Game\mods:
  Game\mods\TarnishedHUD.dll and Game\mods\TarnishedHUD.ini.
- The bar layout must be in place before the game loads the HUD: if the
  bars stop short of their full length (the log says "01_000_fe.gfx was not
  opened after the hook"), lower load_delay in Game\mod_loader_config.ini
  (for example 0-1000).

Changing settings - no restart needed
- With NativeTweaks: System > NativeTweaks > Mods > Tarnished HUD, change the
  values and press Save; they apply in game at once.
- Or edit TarnishedHUD.ini: the mod re-reads it about once per second.
- Turning the mod or a bar off gives that bar its vanilla length back.
- An invalid value is rejected and the active settings stay; see TarnishedHUD.log.

Works with other mods that change the same HUD file in memory (NativeTweaks'
HUD options, Multiple Spirit Ashes): each one changes only its own parts.
If another mod has already changed the bar placements, Tarnished HUD leaves
the layout alone and says so in the log.
Calibrated at 2560x1440; other resolutions should work too.

[ES]
Permite ajustar por separado el ancho visual de las barras de vida, PC y aguante.
Solo cambia lo que se ve: nunca tu vida, PC o aguante reales.

Un único paquete para todas las versiones compatibles: eldenring.exe 2.7.0.0
(1.17), 2.7.1.0 (1.17.1), 2.7.1.1 (1.17.1, ejecutable japonés) y 2.7.2.0
(1.17.2). La DLL detecta la versión y localiza por sí misma lo que necesita en
el juego. Sin archivos de menú: el diseño de las barras (la parte del HUD que
las deja crecer) se aplica en memoria mientras el juego lo carga, así que
también sirven los cargadores que solo cargan DLL. Solo sin conexión y con
Easy Anti-Cheat desactivado.

Instalación
El archivo trae una carpeta DLLs con TarnishedHUD.dll y TarnishedHUD.ini.
Mantén los dos juntos. No cargues Adaptive Bar Scaling a la vez: los dos
cambian las mismas barras. Si tenías la build 4 o anterior, quita su
mod\menu\01_000_fe.gfx (si se queda, no pasa nada).
Probado en el juego: builds anteriores con Mod Organizer 2. La build 5
(1.17.2 y el diseño en memoria) solo se ha comprobado sin el juego, y Mod
Engine 3, Mod Engine 2 y Elden Mod Loader no están probados: los pasos siguen
la configuración de cada cargador. Cada cargador tiene que ser compatible con
tu versión del juego. Se agradecen los informes.

Mod Organizer 2 (probadas builds anteriores)
- Necesita el soporte de Elden Ring en MO2 que carga las DLL de la carpeta
  DLLs de un mod. Instala el archivo como un mod normal y actívalo:
  <MO2>\mods\Tarnished HUD\DLLs\TarnishedHUD.dll y TarnishedHUD.ini.
- El log (TarnishedHUD.log) se escribe en overwrite\DLLs de MO2.

Mod Engine 3 (sin probar)
- Descomprime el archivo junto a tu perfil .me3, por ejemplo en una carpeta
  TarnishedHUD: TarnishedHUD\DLLs\TarnishedHUD.dll (+ INI).
- Añádelo al perfil (ruta relativa al archivo .me3), sin quitar lo demás:
    [[natives]]
    path = "TarnishedHUD/DLLs/TarnishedHUD.dll"
- Inicia el juego con ese perfil.

Mod Engine 2 (sin probar)
- Copia la carpeta DLLs en la carpeta mod de Mod Engine 2:
  <Mod Engine 2>\mod\DLLs\TarnishedHUD.dll y TarnishedHUD.ini.
- En config_eldenring.toml, sección [modengine], conservando las DLL que ya
  cargues:
    external_dlls = [
      "mod\\DLLs\\TarnishedHUD.dll"
    ]
- Inicia el juego con el lanzador de Mod Engine 2.

Elden Mod Loader (sin probar)
- Elden Mod Loader va en ELDEN RING\Game, junto a eldenring.exe (dinput8.dll
  y mod_loader_config.ini), con una carpeta Game\mods.
- Copia el CONTENIDO de DLLs (no la carpeta) en Game\mods:
  Game\mods\TarnishedHUD.dll y Game\mods\TarnishedHUD.ini.
- El diseño de las barras tiene que estar listo antes de que el juego cargue
  el HUD: si las barras no llegan a su largo completo (el log dice
  "01_000_fe.gfx was not opened after the hook"), baja load_delay en
  Game\mod_loader_config.ini (por ejemplo a 0-1000).

Cambiar los ajustes - sin reiniciar
- Con NativeTweaks: Sistema > NativeTweaks > Mods > Tarnished HUD, cambia los
  valores y pulsa Guardar; se aplican en el juego al momento.
- O edita TarnishedHUD.ini: el mod lo vuelve a leer cada segundo más o menos.
- Al desactivar el mod o una barra, esa barra recupera su longitud original.
- Un valor no válido se rechaza y se mantienen los ajustes activos; mira TarnishedHUD.log.

Funciona con otros mods que cambian el mismo archivo del HUD en memoria
(opciones de HUD de NativeTweaks, Multiple Spirit Ashes): cada uno cambia
solo lo suyo. Si otro mod ya cambió la colocación de las barras, Tarnished
HUD deja el diseño como está y lo apunta en el log.
Calibrado a 2560x1440; otras resoluciones también deberían funcionar.
