#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <sys/nearptr.h>

#include "core/memory/allocator.h"
#include "core/text/string.h"
#include "core/math/math.h"
#include "core/math/color.h"

#include "io/memory/stats.h"
#include "io/video/video.h"

#include "screens/screen.h"
#include "screens/game.h"

#include "../data/palette.h"
#include "../data/tiles.h"

/**
 *
 * FIRST STEPS
 * - Render Image
 * - Redender Map (tilemap)
 * - Render Sprite
 * - Multidirectional scroll
 *
 * PROTOTYPE
 *
 * - Multi directional scroll background map
 * - Player pathfinding
 * - Leader following player (cannon fodder)
 *
 */

// int initialize_subsystems(Arena* arena) {
//     // TODO: Implement
// }

int main() {
    if (__djgpp_nearptr_enable() == 0) {
        return 1;
    }

    Arena global_arena = arena_create(MiB(4));  // Reserve 2 GiB of memory TODO: try to make it tighter

    // video_set_mode(VIDEO_MODE_13h);  // Reset screen

    // Check system requirements
    // Video system
    // Memory system
    //

    if (video_init(&global_arena)) return EXIT_FAILURE;

    video_set_palette(palette, palette_color_count);
    video_set_tileset(tiles);
    // Initialize systems

    // Main loop finite state machine
    enum Screen currentScreen = SCREEN_GAME;
    while (currentScreen != SCREEN_EXIT) {
        switch (currentScreen) {
            case SCREEN_GAME:
                currentScreen = gameScreen();
                break;

            default:
                currentScreen = SCREEN_EXIT;
                break;
        }
    }

    // video_set_mode(VIDEO_MODE_Text);

    arena_destroy(&global_arena);

    // Re-enable DJGPP memory access protection
    __djgpp_nearptr_disable();

    return EXIT_SUCCESS;
}