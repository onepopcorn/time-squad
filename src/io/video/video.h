#ifndef _VIDEO_H
#define _VIDEO_H

#include "core/types.h"
#include "core/math/color.h"
#include <stdint.h>

#define VIDEO_MODE_13h 0x13
#define VIDEO_MODE_Text 0x03
#define VIDEO_MEM_START 0xA0000

#define VGA_STATUS_REG 0x3DA
#define VSYNC_BITMASK 0x08

typedef struct Camera {
    int x, y;                // Logical coordinates
    int scroll_x, scroll_y;  // Acumulated scroll
    int width;               // camera width (1 extra column)
    int height;              // camera height (1 extra row)
    int vel_x, vel_y;        // camera velocity
} Camera;

typedef struct VideoContext {
    int width, height;  // viewport size
    Camera* camera;
    uint8_t const* tileset;
} VideoContext;

int video_init(Arena* arena);
void video_set_mode(uint8_t mode);
void video_wait_vsync();
void video_set_palette(const Color palette[], int count);

void video_blit();

void video_camera_update();
void video_camera_render();

void video_set_tileset(const uint8_t* tileset);
void video_draw_tile(int x, int y, int tile);

void video_draw_map(Map* map);
void video_draw_map_col(int col, int row, int x, int cam_scroll_y);
void video_draw_map_row(int row, int col, int y, int cam_sroll_x);

#endif  // _VIDEO_H
