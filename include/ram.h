#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    uint64_t total;
    uint64_t free;
    uint64_t used;
    uint64_t available;
    uint64_t buffers;
    uint64_t cached;
    uint64_t swap_total;
    uint64_t swap_free;
    uint64_t swap_used;
    uint64_t zswap;
    uint64_t zswapped;
    uint64_t dirty;
    uint64_t per_cpu;
    double used_pct;
} RAM;

RAM *ram_get_info(void);

void free_ram(RAM *ram);

#ifdef __cplusplus
}
#endif
