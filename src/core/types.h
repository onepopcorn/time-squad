/**
 * This file contains only forward type declarations to be used
 * across the whole code base to prevent include hell.
 *
 * It does NOT include anything other than type declarations.
 *
 */
#ifndef _CORE_TYPES_H
#define _CORE_TYPES_H

// core/memory/allocator.h
typedef struct Arena Arena;

// core/math/geom.h
typedef struct Vec2 Vec2;
typedef struct Rect Rect;

// core/math
typedef struct Color Color;

// core/text/string.h
typedef struct String String;

// core/map/map.h
typedef struct Map Map;

#endif  // _CORE_TYPES_H