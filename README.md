# Johnny Castaway live wallpaper

Run the 1992 *Johnny Castaway* screensaver as a live desktop wallpaper on
Windows, using [Lively Wallpaper](https://github.com/rocksdanister/lively) and
the open-source [Johnny Reborn](https://github.com/xesf/jc_reborn) engine
compiled to WebAssembly.

Johnny lives his life on the island exactly as the screensaver did: the story
carries on day by day, and progress is kept across reboots.

This is a non-commercial fan project, made as a tribute to *Johnny Castaway*
and to the Dynamix team who created him in 1992. It exists to keep a much-loved
piece of early PC history running on modern desktops. It is not affiliated
with or endorsed by Sierra On-Line, Dynamix, Activision or Microsoft, and it
sells nothing and distributes none of their artwork.

> **You need your own copy of Johnny Castaway.** This repository contains no
> artwork or game data. The original files (`RESOURCE.MAP` and `RESOURCE.001`)
> are still copyrighted by Sierra On-Line / Dynamix and are not included.

## Quick start

1. Clone or download this repository.
2. Copy `RESOURCE.MAP` and `RESOURCE.001` from your copy of Johnny Castaway into
   `assets\`. They sit next to `SCRANTIC.SCR` in the original install. On the
   original install disk they may be compressed (`RESOURCE.00_`); expand them
   with `expand RESOURCE.00_ RESOURCE.001` and `expand RESOURCE.MA_ RESOURCE.MAP`.

   Johnny Castaway is no longer sold. If you don't have your original copy, the
   screensaver has been widely preserved by software-archive sites; whether to
   download it from one is up to you.
3. In PowerShell, from the repository folder:

   ```powershell
   powershell -ExecutionPolicy Bypass -File .\build-wallpaper.ps1 -Open
   ```

   This packs the data into the page, builds `dist\johnny-castaway.zip`, and
   opens the page in your browser so you can check Johnny is playing.
4. Install Lively Wallpaper (Microsoft Store), drag `dist\johnny-castaway.zip`
   into its library and set it as your wallpaper.
5. In Lively's settings, turn on **Start with Windows**.

To try it without building anything, open `wallpaper\index.html` in a browser
and pick the two data files when it asks.

The built zip contains the copyrighted data, so keep it for your own use and
don't share it.

## Settings

In Lively, click the brush icon (Customise) on the wallpaper:

| Setting | Options |
|---|---|
| Scaling | Sharp (whole pixels, default), Fit screen, Fill screen (crop) |
| Around the picture | Extend sky and sea (default), Solid colour |
| Solid colour | Any colour, used with "Solid colour" |

"Extend sky and sea" fills the space around the 640×480 picture on a widescreen
monitor with a softened average of the picture's edges, so the sea appears to
carry on to the edge of the screen.

## How it works

| Path | What it is |
|---|---|
| `wallpaper/index.html` | The wallpaper page: scaling, edge fill, Lively settings, data loading |
| `wallpaper/jc_reborn.js` | The engine as one self-contained file (WebAssembly embedded), so it loads from disk without a web server |
| `wallpaper/Lively*.json` | Lively metadata and settings |
| `build-wallpaper.ps1` | Packs your data files into `wallpaper/data/jc-data.js` and builds the Lively zip |
| `engine/` | Johnny Reborn source with the wallpaper changes applied |
| `tools/jc_reborn-wallpaper.patch` | The same changes as a patch against upstream |

### Changes to the engine

Based on [xesf/jc_reborn](https://github.com/xesf/jc_reborn) at commit
`473efcf`. The changes only affect the web build, and most sit behind a
`JC_WALLPAPER` build option:

- **Drawing fixed.** The upstream web build creates a WebGL context on the
  canvas and then asks for a 2D one, which fails, so nothing is drawn. It also
  copied pixels in the wrong byte order with zero alpha. The new code converts
  to RGBA, sets alpha and reuses one buffer per frame.
- **Input ignored.** The screensaver quits on any key press; the wallpaper
  build doesn't listen for keys.
- **Story progress saved.** The engine's progress file is kept in the browser's
  IndexedDB, so Johnny carries on after a restart.
- **Single-file build** (`-sSINGLE_FILE=1`), plus an entry point
  (`engine/wallpaper_main.c`) that the page calls once the data is loaded.

### Rebuilding the engine

Needs the [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html).
From `engine/`:

```
emcmake cmake -B build-wp -DJC_WALLPAPER=ON -DCMAKE_BUILD_TYPE=Release
cmake --build build-wp
```

Then copy `build-wp/jc_reborn.js` to `wallpaper/`. The included build used
Emscripten 3.1.6.

## Known limits

- No sound: the engine's web audio output isn't implemented upstream yet.
- `build-wallpaper.ps1` is new and has had little testing. If it fails, the
  page also loads `wallpaper/data/RESOURCE.MAP` and `RESOURCE.001` directly
  when served over HTTP.

## Credits and licence

- *Johnny Castaway* by Dynamix, published by Sierra On-Line as part of the
  Screen Antics series (1992). All artwork and data belong to their owners;
  this project is a tribute to their work.
- Johnny Reborn engine © 2019 Jeremie Guillaume
  ([jno6809/jc_reborn](https://github.com/jno6809/jc_reborn)), with the
  cross-platform and web work in Alexandre Fontoura's (xesf)
  [fork](https://github.com/xesf/jc_reborn).
- This project is licensed under the GNU General Public License v3.0, the same
  as the engine. See [LICENSE](LICENSE).
