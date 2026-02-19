#ifndef _ASSETS_H
#define _ASSETS_H

#include <stdint.h>

#define GFX_MAGIC 0x47465821  // GFX!

// Chunk IDs
#define CHUNK_SPRT 0x53505254
#define CHUNK_TILE 0x54494C45
#define CHUNK_ANIM 0x414E494D

#pragma pack(push, 1)

typedef struct GraphicsFileHeader {
    uint32_t magic;
    uint16_t version;
    uint16_t chunk_count;
} GraphicsFileHeader;

typedef struct GraphicsFileChunk {
    uint32_t id;      // e.g. TILE, SPRT, ANIM
    uint32_t offset;  // from file start
    uint32_t size;    // bytes
} GraphicsFileChunk;

typedef struct TilesChunkHeader {
    uint16_t tile_width;
    uint16_t tile_height;
    uint16_t tile_count;
} TilesChunkHeader;

typedef struct SpritesChunkHeader {
    uint16_t sprite_count;
} SpritesChunkHeader;

typedef struct SpriteHeader {
    uint16_t width;
    uint16_t height;
    uint32_t data_size;  //  compressed size
    uint16_t id;         // or index
} SpriteHeader;

#pragma pack(pop);

#endif  // _ASSETS_H