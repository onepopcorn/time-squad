#ifndef _MAPFILE_H
#define _MAPFILE_H

#include <stdint.h>

#define MSN_MAGIC 0x4D495353  // MISS

// Chunk IDs
#define CHUNK_PALT 0x50414c54
#define CHUNK_MAPD 0x4d415044
#define CHUNK_TEXT 0x54455854

#pragma pack(push, 1)
typedef struct MissionFileHeader {
    uint32_t magic;
    uint16_t version;
    uint16_t chunk_count;
} MissionFileHeader;

typedef struct MissionFileChunk {
    uint32_t id;      // 4 chars e.g MAPD, PALT
    uint32_t offset;  // from file start
    uint32_t size;    // bytes
} MissionFileChunk;

typedef struct MapDataChunkHeader {
} MapDataChunkHeader;

typedef struct PaletteDataChunkHeader {
} PaletteDataChunkHeader;

#pragma pack(pop)

#endif  // _MAPFILE_H