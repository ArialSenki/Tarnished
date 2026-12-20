# Tarnished Vitals v2 · Nexus file 51459

[Release files](https://github.com/ArialSenki/Tarnished/releases/tag/vitals-2) · [Current guide](https://github.com/ArialSenki/Tarnished) · [Nexus Mods](https://www.nexusmods.com/eldenring/mods/11105?tab=files)

This source corresponds to **file 51459** for Elden Ring 1.17.1 worldwide (`2.7.1.0`). The other upload under the same Nexus version, file 51439, requires 1.17 (`2.7.0.0`). I couldn’t confirm its source.

## Rebuild file 51459

On Windows x64, run the following command with Zig 0.13.0 in this folder.

```powershell
zig cc -target x86_64-windows-gnu -std=c11 -O2 -Wall -Wextra -Werror -DTV_VITALS_ONLY -shared TarnishedVitals.c -o TarnishedVitals.dll -lversion
```

I restored the one startup log line that had changed in my saved copy. The rebuilt DLL matches the six code and data sections of the original. The timestamp and build identifier differ. The ZIP on the release page is the original upload.

Keep `TarnishedVitals.ini` next to the DLL and restart the game after changing the settings. Play offline.
