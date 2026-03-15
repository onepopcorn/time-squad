#include "video.h"

#include <stdint.h>
#include <dpmi.h>
#include <pc.h>
#include <stdint.h>
#include <sys/nearptr.h>
#include <string.h>

#include "core/types.h"
#include "core/memory/allocator.h"
#include "core/math/color.h"
#include "core/math/math.h"
#include "core/map/map.h"

#define SCREEN_W 320
#define SCREEN_H 200
#define TILE_SIZE 16

static uint8_t* back_buffer;    // circular buffer to manage background multidirectional scroll
static uint8_t* screen_buffer;  // screen buffer to compose background and sprites before render to vram
static VideoContext* ctx;
static Map* current_map;

int video_init(Arena* arena) {
    Camera* cam = (Camera*)arena_alloc_align(arena, sizeof(Camera), A_ALIGN_4);
    if (!cam) return 1;

    *cam = (Camera){
        .x = 0,         // camera x position in map coordinates. Used to know next map column to draw
        .y = 0,         // camera y position in map coordinates. Uused to know next map row to draw
        .scroll_x = 0,  // x position of camera circular buffer in pixels
        .scroll_y = 0,  // y position of camera circular buffer in pixels
        .vel_x = 1,
        .vel_y = 1,
        .width = SCREEN_W + TILE_SIZE,                        // Add 1 extra column for scrolling (336px)
        .height = ROUND_UP(SCREEN_H, TILE_SIZE) + TILE_SIZE,  // Round up to a full tile and add 1 extra row (224px)
        // .width = SCREEN_W,                        // Add 1 extra column for scrolling (336px)
        // .height = ROUND_UP(SCREEN_H, TILE_SIZE),  // Round up to a full tile and add 1 extra row (224px)
    };

    ctx = (VideoContext*)arena_alloc_align(arena, sizeof(VideoContext), A_ALIGN_4);
    if (!ctx) return 1;

    ctx->camera = cam;
    ctx->width = SCREEN_W;   // viewport width (a.k.a. screen width)
    ctx->height = SCREEN_H;  // viewport height (a.k.a. screen height)

    back_buffer = (uint8_t*)arena_alloc_align(arena, cam->width * cam->height, A_ALIGN_4);
    if (!back_buffer) return 1;

    screen_buffer = (uint8_t*)arena_alloc_align(arena, ctx->width * ctx->height, A_ALIGN_4);
    if (!screen_buffer) return 1;

    video_set_mode(VIDEO_MODE_13h);

    return 0;
}

void video_set_palette(const Color palette[], int count) {
    outportb(0x3C8, 0);
    for (int i = 0; i < 256; i++) {
        outportb(0x3C9, palette[i].r);
        outportb(0x3C9, palette[i].g);
        outportb(0x3C9, palette[i].b);
    }
}

/**
 * Set video to given mode
 *
 * @param mode Video mode to set
 */
void video_set_mode(uint8_t mode) {
    __dpmi_regs regs = {0};
    regs.h.ah = 0x00;
    regs.h.al = mode;
    __dpmi_int(0x10, &regs);
}

/**
 * Wait for vertical sync to start (CRT trace finishes)
 *
 */
void video_wait_vsync() {
    // wait until current vsync ends if in the middle of one
    while ((inportb(VGA_STATUS_REG) & VSYNC_BITMASK) != 0);
    // wait until next vsync starts
    while ((inportb(VGA_STATUS_REG) & VSYNC_BITMASK) == 0);
}

/**
 *  Copy from backbuffer to vram
 *
 */
void video_blit() {
    uint8_t* vram = (uint8_t*)(VIDEO_MEM_START + __djgpp_conventional_base);
    int screen_mem = SCREEN_W * SCREEN_H;

    asm volatile(
        "cld\n\t"              // Clear direction flag (forward copying)
        "rep movsd\n\t"        // Copy ECX DWORDs from ESI (backbuffer) to EDI (VGA memory)
        :                      /* no output */
        : "S"(screen_buffer),  // ESI = backbuffer source
          "D"(vram),           // EDI = VGA memory destination
          "c"(screen_mem / 4)  // ECX = Number of DWORDs to copy (320*200/4)
        : "memory");
}

/**
 * Copy given tile number from tilset to back_buffer
 * at given local coordinates (i.e. back_buffer coordinates)
 *
 */
inline void video_draw_tile(int x, int y, int tile) {
    int const width = ctx->camera->width;

    int const offset = tile * TILE_SIZE * TILE_SIZE;  // tile_idx = tile_num * tile_width * tile_height
    uint8_t* src = (uint8_t*)&ctx->tileset[offset];
    uint8_t* dst = &back_buffer[(y * width) + x];

    // Copy row chunks
    for (int i = 0; i < TILE_SIZE; i++) {
        memcpy(dst, src, TILE_SIZE);
        src += TILE_SIZE;
        dst += width;
    }
}

inline void video_set_tileset(const uint8_t* tileset) {
    ctx->tileset = tileset;
}

/**
 * Render camera data to screen_buffer
 *
 * TODO: Review render to make scroll_y ciruclar like scroll_x
 *
 */
void video_camera_render() {
    int scroll_x = ctx->camera->scroll_x;
    int scroll_y = ctx->camera->scroll_y;

    int src_w = ctx->camera->width;
    int src_h = ctx->camera->height;
    int dst_h = ctx->height;
    int dst_w = ctx->width;

    int len = src_w - scroll_x;

    // Optimized in theory
    if (len > dst_w) {
        for (int y = 0; y < dst_h; y++) {
            int src_y = y + scroll_y;
            if (src_y >= src_h)
                src_y -= src_h;

            uint8_t* src_row = back_buffer + src_y * src_w;
            uint8_t* src = src_row + scroll_x;
            uint8_t* dst = screen_buffer + y * dst_w;

            memcpy(dst, src, dst_w);
        }
    } else {
        for (int y = 0; y < dst_h; y++) {
            int src_y = y + scroll_y;
            if (src_y >= src_h)
                src_y -= src_h;

            uint8_t* src_row = back_buffer + src_y * src_w;
            uint8_t* src = src_row + scroll_x;
            uint8_t* dst = screen_buffer + y * dst_w;

            memcpy(dst, src, len);
            memcpy(dst + len, src_row, dst_w - len);
        }
    }
}

/**
 *
 */
// static inline int wrap_scroll(int value, int max) {
//     if (value < 0) return value + max;
//     if (value >= max) return value - max;
//     return value;
// }
/**
 *
 *
 */
inline void video_camera_update() {
    Camera* camera = ctx->camera;
    int cam_w = camera->width;
    int cam_h = camera->height;
    int vel_x = camera->vel_x;
    int vel_y = camera->vel_y;
    int cam_x = camera->x + vel_x;
    int cam_y = camera->y + vel_y;
    int cam_scroll_x = camera->scroll_x + vel_x;
    int cam_scroll_y = camera->scroll_y + vel_y;
    int max_x = current_map->width * TILE_SIZE - SCREEN_W;
    int max_y = current_map->height * TILE_SIZE - SCREEN_H;

    // Boundary bounce (debugging)
    if (cam_x <= 0 || cam_x >= max_x) camera->vel_x *= -1;
    if (cam_y <= 0 || cam_y >= max_y) camera->vel_y *= -1;

    // Clamp camera position BEFORE scroll wrapping (fixes diagonal movement glitches)
    if (cam_x < 0) cam_x = 0;
    if (cam_x > max_x) cam_x = max_x;
    if (cam_y < 0) cam_y = 0;
    if (cam_y > max_y) cam_y = max_y;

    // WRAP SCROLL VALUES (for circular buffer)
    if (cam_scroll_x < 0)
        cam_scroll_x += cam_w;
    else if (cam_scroll_x >= cam_w)
        cam_scroll_x -= cam_w;

    if (cam_scroll_y < 0)
        cam_scroll_y += cam_h;
    else if (cam_scroll_y >= cam_h)
        cam_scroll_y -= cam_h;

    // Check map x boundaries and draw column if needed
    if (cam_x > 0 && cam_x <= max_x && cam_x <= max_x) {
        if (cam_x % TILE_SIZE == 0) {
            if (vel_x > 0) {
                // Scrolling >
                int map_col = cam_x / TILE_SIZE + SCREEN_W / TILE_SIZE;
                int map_row = cam_y / TILE_SIZE;
                int x = (cam_scroll_x + SCREEN_W) % cam_w;
                video_draw_map_col(map_col, map_row, x, cam_scroll_y);
            } else if (vel_x < 0) {
                // Scrolling <
                int map_col = cam_x / TILE_SIZE - 1;
                int map_row = cam_y / TILE_SIZE;
                int x = (cam_scroll_x - TILE_SIZE + cam_w) % cam_w;
                video_draw_map_col(map_col, map_row, x, cam_scroll_y);
            }
        }
    }

    // Check map y boundaries and draw row if needed
    if (cam_y > 0 && cam_y <= cam_h && cam_y <= max_y) {
        if (cam_y % TILE_SIZE == 0) {
            if (vel_y > 0) {
                // Scrolling v
                int map_row = cam_y / TILE_SIZE + SCREEN_H / TILE_SIZE;
                int map_col = cam_x / TILE_SIZE;
                int y = (cam_scroll_y + SCREEN_H) % cam_h;
                video_draw_map_row(map_row, map_col, y, cam_scroll_x);
            } else if (vel_y < 0) {
                // Srolling ^
                int map_row = cam_y / TILE_SIZE - 1;
                int map_col = cam_x / TILE_SIZE;
                int y = (cam_scroll_y - TILE_SIZE + cam_h) % cam_h;
                video_draw_map_row(map_row, map_col, y, cam_scroll_x);
            }
        }
    }

    camera->x = cam_x;
    camera->y = cam_y;
    camera->scroll_x = cam_scroll_x;
    camera->scroll_y = cam_scroll_y;
}

/**
 * Copy given map column data from map to
 * back_buffer at given x local coordinate
 * (i.e. back_buffer coordinate)
 *
 * TODO: Needs to take into account scoll_y
 *
 */
void video_draw_map_col(int col, int row, int x, int scroll_y) {
    int height = ctx->camera->height;
    int map_w = current_map->width;
    int map_h = current_map->height;

    // Only draw tiles that exist in the map
    int num_rows = height / TILE_SIZE;
    if (row + num_rows > map_h) {
        num_rows = map_h - row;  // Clamp to map bounds
    }
    if (num_rows <= 0) return;  // Nothing to draw

    const uint8_t* src = current_map->tiles + col + (row * map_w);

    // scroll_y may be sub-tile aligned (cam_y % TILE_SIZE != 0).
    // Align the start y to the tile boundary that contains scroll_y so tiles
    // are placed at the correct pixel position in the buffer.
    int sub_y = scroll_y % TILE_SIZE;
    int tile_start_y = (scroll_y - sub_y + height) % height;

    for (int i = 0; i < num_rows; i++) {
        int y = (tile_start_y + i * TILE_SIZE) % height;
        video_draw_tile(x, y, *src);
        src += map_w;
    }
}

/**
 * Copy given map row data from map to
 * back_buffer at given y local coordinate
 * (i.e. back_buffer coordinate)
 *
 *
 * @param row Map row to be drawn
 * @param y   Backbuffer y coordinate where to draw the row
 *
 */
void video_draw_map_row(int row, int col, int y, int scroll_x) {
    int width = ctx->camera->width;
    int map_w = current_map->width;

    // Only draw tiles that exist in the map
    int num_cols = width / TILE_SIZE;
    const uint8_t* src = current_map->tiles + (map_w * row) + col;

    // scroll_x may be sub-tile aligned (cam_x % TILE_SIZE != 0).
    // Align the start x to the tile boundary that contains scroll_x so tiles
    // are placed at the correct pixel position in the buffer.
    int sub_x = scroll_x % TILE_SIZE;
    int tile_start_x = (scroll_x - sub_x + width) % width;

    for (int i = 0; i < num_cols; i++) {
        int x = (tile_start_x + i * TILE_SIZE) % width;
        video_draw_tile(x, y, *src++);
    }
}

/**
 * Sets current map pointer and
 * draws given map to back buffer using
 * initial camera settings.
 *
 * TODO: Allow render initial camera position
 */
void video_draw_map(Map* map) {
    current_map = map;
    Camera* cam = ctx->camera;
    int w = map->width;
    int h = map->height;

    int const cols = cam->width / TILE_SIZE;
    int const rows = cam->height / TILE_SIZE;

    const uint8_t* tiles = map->tiles;

    int init_col = cam->x / TILE_SIZE;
    int init_row = cam->y / TILE_SIZE;

    for (int y = 0; y < rows && y < h; y++) {
        for (int x = 0; x < cols && x < w; x++) {
            video_draw_tile(x * TILE_SIZE, y * TILE_SIZE, tiles[(y * w + x) + (init_col + init_row * w)]);
        }
    }
}

/**
 * Draws to screen_buffer (or foreground layer)
 *
 */
void video_draw_sprite() {}