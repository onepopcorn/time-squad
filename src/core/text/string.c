#include "string.h"

#include <string.h>
#include "core/memory/allocator.h"

String* string_create(Arena* arena, const char* text) {
    if (!text) return NULL;

    uint32_t length = (uint32_t)strlen(text);

    uint32_t total_size = sizeof(String) + length + 1;  // +1 Null terminator
    String* s = (String*)arena_alloc_align(arena, total_size, A_ALIGN_8);

    if (s) {
        s->length = length;
        memcpy(s->data, text, length);
        s->data[length] = '\0';  // Always null terminate for C compatibility
    }

    return s;
}