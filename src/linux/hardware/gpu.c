#include "base.h"
#include "file.h"
#include "io.h"
#include "gpu.h"
#include <dlfcn.h>

bool nvml_open(void)
{
    nvml.lib = dlopen("libnvidia-ml.so.1", RTLD_LAZY);
    if (nvml.lib == NULL) {
        return false;
    }

    init_fn init    = (init_fn)dlsym(nvml.lib, "nvmlInit_v2");
    nvml.shutdown   = (shutdown_fn)(dlsym(nvml.lib, "nvmlShutdown"));
    nvml.get_handle = (handle_fn)dlsym(nvml.lib, "nvmlDeviceGetHandleByPciBusId_v2");
    nvml.get_memory  = (memory_fn)dlsym(nvml.lib, "nvmlDeviceGetMemoryInfo");
    nvml.get_temp   = (temp_fn)dlsym(nvml.lib, "nvmlDeviceGetTemperature");
    nvml.get_util   = (util_fn)dlsym(nvml.lib, "nvmlDeviceGetUtilizationRates");
    nvml.get_power  = (power_fn)dlsym(nvml.lib, "nvmlDeviceGetPowerUsage");
    nvml.get_clock  = (clock_fn)dlsym(nvml.lib, "nvmlDeviceGetClockInfo");

    if (!init ||
        !nvml.shutdown ||
        !nvml.get_handle ||
        !nvml.get_memory ||
        !nvml.get_temp ||
        !nvml.get_power ||
        !nvml.get_clock ||
        init() != 0) {
        dlclose(nvml.lib);
        memset(&nvml, 0, sizeof(nvml));
        return false;
    }

    return true;
}

void nvml_close(void)
{
    if (nvml.lib != NULL) {
        nvml.shutdown();
        dlclose(nvml.lib);
        memset(&nvml, 0, sizeof(nvml));
    }
}

static
void nvidia_parse_vram(GPU *gpu)
{
    nvmlDevice_t dev;
    nvmlMemory_t mem;

    if (nvml.lib == NULL) {
        return;
    }

    if (nvml.get_handle(gpu->pci_slot_name, &dev) != 0 ||
        nvml.get_memory(dev, &mem) != 0) {
        return;
    }
    
    gpu->vram_total = mem.total;
    gpu->vram_used = mem.used;
}

void nvidia_read_stats(const char *pci_slot, GPUStats *stats)
{
    nvmlDevice_t dev;
    nvmlUtilization_t util;
    unsigned int value;

    stats->load_pct  = -1;
    stats->temp_c    = -1;
    stats->clock_mhz = -1;
    stats->power_w   = -1.0f;

    if (nvml.lib == NULL ||
        nvml.get_handle(pci_slot, &dev) != 0) {
        return;
    }

    if (nvml.get_temp(dev, 0, &value) == 0) {
        stats->temp_c = value;
    }

    if (nvml.get_util != NULL && nvml.get_util(dev, &util) == 0) {
        stats->load_pct = util.load;
    }

    if (nvml.get_power != NULL && nvml.get_power(dev, &value) == 0) {
        stats->power_w = value / 1000.0f;
    }

    if (nvml.get_clock != NULL && nvml.get_clock(dev, 0, &value) == 0) {
        stats->clock_mhz = value;
    }
}

static
void gpu_handle_nvidia(GPU *gpu)
{
    /* NVIDIA driver exposes detailed information via procfs */
    char *n_info = sysfs_read_attr_fmt("\t", "/proc/driver/nvidia/gpus/%s/information", gpu->pci_slot_name);
    if (n_info != NULL) {
        gpu->model    = str_find_value(n_info, "Model:  ", "\n");
        gpu->irq      = str_find_value(n_info, "IRQ:   ", "\n");
        gpu->uuid     = str_find_value(n_info, "UUID:  ", "\n");
        gpu->vbios    = str_find_value(n_info, "Video BIOS:  ", "\n");
        gpu->bus_type = str_find_value(n_info, "Bus Type:  ", "\n");
        gpu->firmware = str_find_value(n_info, "GPU Firmware:  ", "\n");
        free(n_info);
    }

    /* Retrieve global NVIDIA kernel module version */
    char *k_version = file_read_stripped("/proc/driver/nvidia/version", ":", false);
    if (k_version != NULL) {
        gpu->kernel_version = str_find_value(k_version, "NVRM version", "\n");
        free(k_version);
    }

    /** Retrieve NVIDIA metrics from a NVML **/
    nvidia_parse_vram(gpu);
    nvidia_read_stats(gpu->pci_slot_name, &gpu->stats);
}

static
GPU *gpu_parse_sysfs(const char *card_name)
{
    /* Read PCI Vendor ID to verify hardware presence */
    char *vendor = sysfs_read_attr_fmt("\n", "/sys/class/drm/%s/device/vendor", card_name);
    if (vendor == NULL) {
        return NULL;
    }

    GPU *gpu = calloc(1, sizeof(*gpu));
    if (gpu == NULL) {
        free(vendor);
        return NULL;
    }

    gpu->vendor = vendor;
    gpu->stats.temp_c = -1;
    gpu->stats.load_pct  = -1;
    gpu->stats.power_w   = -1.0f;
    gpu->stats.clock_mhz = -1;

    /* Basic PCI identifiers */
    gpu->device_id     = sysfs_read_attr_fmt("\n", "/sys/class/drm/%s/device/device", card_name);
    gpu->subsys_device = sysfs_read_attr_fmt("\n", "/sys/class/drm/%s/device/subsystem_device", card_name);
    gpu->subsys_vendor = sysfs_read_attr_fmt("\n", "/sys/class/drm/%s/device/subsystem_vendor", card_name);

    /* Parse uevent file for driver and slot information */
    char *uevent = sysfs_read_attr_fmt("=", "/sys/class/drm/%s/device/uevent", card_name);
    if (uevent != NULL) {
        gpu->driver        = str_find_value(uevent, "DRIVER", "\n");
        gpu->pci_id        = str_find_value(uevent, "PCI_ID", "\n");
        gpu->pci_subsys    = str_find_value(uevent, "PCI_SUBSYS_ID", "\n");
        gpu->pci_slot_name = str_find_value(uevent, "PCI_SLOT_NAME", "\n");
        free(uevent);
    }

    /* Check for vendor-specific extended data (e.g., NVIDIA) */
    if (gpu->vendor != NULL && strcmp(gpu->vendor, PCI_VENDOR_NVIDIA) == 0 && gpu->pci_slot_name != NULL) {
        gpu_handle_nvidia(gpu);
    }

    return gpu;
}

static
void *gpu_parse_entry(const char *name)
{
    if (strncmp(name, "card", 4) == 0 && isdigit((unsigned char)name[4])) {
        return (void *)gpu_parse_sysfs(name);
    }

    return NULL;
}

GPU **gpu_get_all(int *count)
{
    nvml_open();

    GPU **gpus = (GPU **)sysfs_enumerate("/sys/class/drm", gpu_parse_entry, MAX_GPUS, count);

    nvml_close();

    return gpus;
}

void free_gpu(GPU *gpu)
{
    if (gpu == NULL) {
        return;
    }
    free(gpu->model);
    free(gpu->irq);
    free(gpu->uuid);
    free(gpu->vbios);
    free(gpu->bus_type);
    free(gpu->firmware);
    free(gpu->kernel_version);
    free(gpu->vendor);
    free(gpu->device_id);
    free(gpu->subsys_vendor);
    free(gpu->subsys_device);
    free(gpu->driver);
    free(gpu->pci_id);
    free(gpu->pci_subsys);
    free(gpu->pci_slot_name);
    free(gpu);
}

DEFINE_FREE_ARRAY(free_gpus, GPU, free_gpu)

