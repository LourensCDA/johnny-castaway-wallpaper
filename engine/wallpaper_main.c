/*
 *  This file is part of 'Johnny Reborn' (live-wallpaper build).
 *  License: GPL-3.0-or-later, as the rest of the engine.
 *
 *  Entry point the wallpaper page calls once the data files are in place.
 *  The page starts the engine itself (INVOKE_RUN=0) so it can first load
 *  RESOURCE.MAP / RESOURCE.001 into the virtual file system.
 */

#if defined(PLATFORM_WEB) && defined(JC_WALLPAPER)

#include <emscripten.h>

int main(int argc, char **argv);

EMSCRIPTEN_KEEPALIVE int jc_wallpaper_main(void)
{
    static char *argv[] = { "jc_reborn", "window", "nosound", 0 };
    return main(3, argv);
}

#endif
