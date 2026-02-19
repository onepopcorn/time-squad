#ifndef _MAP_H
#define _MAP_H

#include <stdint.h>

struct Map {
    int width;
    int height;
    const uint8_t* tiles;
};

#endif  // _MAP_H