#include "game.h"

#include <stdio.h>

#include "core/map/map.h"
#include "core/types.h"
#include "screen.h"
#include "io/video/video.h"

#include "../data/map.h"

enum Screen gameScreen() {
    enum Screen nextScreen = SCREEN_EXIT;

    // drap_map
    // video_draw_tile(16, 16, 17);
    Map m = (Map){.width = map_w, .height = map_h, .tiles = map};
    video_draw_map(&m);
    // video_draw_map_col(17, 0);
    // video_draw_map_row(8, 16);
    while (1) {
        // Update entities
        // Check collisions
        // Render background
        // Render Sprites

        video_camera_update();
        video_camera_render();
        video_wait_vsync();
        video_blit();
    }
    return nextScreen;
}