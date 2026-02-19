#ifndef _STRING_H
#define _STRING_H

#include <stdint.h>
#include "core/types.h"

#define STATIC_STR(name, content)   \
    static const struct {           \
        uint32_t length;            \
        char data[sizeof(content)]; \
    } name = {sizeof(content) - 1, content}

struct String {
    uint32_t length;
    char data[];
};

String* string_create(Arena* arena, const char* text);

#endif  // _STRING_H