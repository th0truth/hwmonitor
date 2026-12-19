#include "base.h"
#include "file.h"
#include "io.h"
#include "ram.h"

RAM *ram_get_info(void)
{
    RAM *ram = calloc(1, sizeof(*ram));
    if (ram == NULL) {
        return NULL;
    }

    char *info = file_read_stripped("/proc/meminfo", NULL, false);
    if (info == NULL) {
        free(ram);
        return NULL;
    }
 
    ram->total      = str_parse_value(info, "MemTotal", "kB");
    ram->free       = str_parse_value(info, "MemFree", "kB");
    ram->available  = str_parse_value(info, "MemAvailable", "kB");
    ram->buffers    = str_parse_value(info, "Buffers", "kB");
    ram->cached     = str_parse_value(info, "Cached", "kB");
    ram->swap_total = str_parse_value(info, "SwapTotal", "kB");
    ram->swap_free  = str_parse_value(info, "SwapFree", "kB");
    ram->zswap      = str_parse_value(info, "Zswap", "kB");
    ram->zswapped   = str_parse_value(info, "Zswapped", "kB");
    ram->dirty      = str_parse_value(info, "Dirty", "kB");
    ram->per_cpu    = str_parse_value(info, "Percpu", "kB");

    /* Calculation for actual "used" application memory */
    ram->used = ram->total - ram->free - ram->buffers - ram->cached;
 
    /* Prevent underflow just in case kernel reports weird numbers during race conditions */
    if (ram->total < (ram->free + ram->buffers + ram->cached)) {
        ram->used = 0;
    }

    /* Calculation for "used" in percentages */
    ram->used_pct = ram->total > 0 ? ((double)ram->used / ram->total) * 100.0 : 0.0;

    ram->swap_used = ram->swap_total > ram->swap_free ? (ram->swap_total - ram->swap_free) : 0;

    free(info);
    return ram;
}

void free_ram(RAM *ram)
{
    if (ram != NULL) {
        free(ram);
    }
}
