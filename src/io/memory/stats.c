#include <dpmi.h>
#include <go32.h>
#include <stdio.h>

#include "stats.h"

void memory_get_stats(MemoryState* state) {
    unsigned long dpmi_page_size;

    __dpmi_memory_info dpmi_mem;
    __dpmi_free_mem_info dpmi_free_mem;

    __dpmi_get_page_size(&dpmi_page_size);
    __dpmi_get_memory_information(&dpmi_mem);
    __dpmi_get_free_memory_information(&dpmi_free_mem);

    state->available = (dpmi_free_mem.total_number_of_free_pages * dpmi_page_size) / 1024;
    state->total = (dpmi_free_mem.total_number_of_physical_pages * dpmi_page_size) / 1024;
}