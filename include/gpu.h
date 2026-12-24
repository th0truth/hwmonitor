#pragma once

#include "base.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_GPUS 16

#define PCI_VENDOR_NVIDIA "0x10de"
#define PCI_VENDOR_INTEL  "0x8086"
#define PCI_VENDOR_AMD    "0x1002"

typedef struct nvmlDevice_st *nvmlDevice_t;
typedef struct {
    uint64_t total;
    uint64_t free;
    uint64_t used;    
} nvmlMemory_t;

typedef struct {
    unsigned int load;
    unsigned int memory;
} nvmlUtilization_t;

typedef int (*init_fn)(void);
typedef int (*shutdown_fn)(void);
typedef int (*handle_fn)(const char *bus_id, nvmlDevice_t *dev);
typedef int (*memory_fn)(nvmlDevice_t dev, nvmlMemory_t *mem);
typedef int (*temp_fn)(nvmlDevice_t dev, int sensor, unsigned int *celsius);

typedef int (*util_fn)(nvmlDevice_t dev, nvmlUtilization_t *util);
typedef int (*power_fn)(nvmlDevice_t dev, unsigned int *mw);
typedef int (*clock_fn)(nvmlDevice_t dev, int type, unsigned int *mhz);

static struct {
    void       *lib;
    shutdown_fn shutdown;
    handle_fn   get_handle;
    memory_fn   get_memory;
    temp_fn     get_temp;
    util_fn     get_util;
    power_fn    get_power;
    clock_fn    get_clock;
} nvml;

typedef struct {
    int load_pct;
    int temp_c;
    int clock_mhz;
    float power_w;
} GPUStats;

typedef struct {
    char *model;
    char *irq;
    char *uuid;
    char *vbios;
    char *bus_type;
    char *firmware;
    char *kernel_version;
    char *vendor;
    char *device_id;
    char *subsys_vendor;
    char *subsys_device;
    char *driver;
    char *pci_id;
    char *pci_subsys;
    char *pci_slot_name;
    GPUStats stats;
    uint64_t vram_total;
    uint64_t vram_used;
} GPU;

GPU **gpu_get_all(int *count);

bool nvml_open(void);
void nvml_close(void);
void nvidia_read_stats(const char *pci_slot, GPUStats *stats);

void free_gpu(GPU *gpu);
void free_gpus(GPU **gpus, int count);

#ifdef __cplusplus
}
#endif
