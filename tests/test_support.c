#include "base.h"

#include "battery.h"
#include "cpu.h"
#include "display.h"
#include "gpu.h"
#include "mainboard.h"
#include "network.h"
#include "os.h"
#include "ram.h"
#include "storage.h"

BATTERY *battery_get_info(void)
{
    return NULL;
}

void free_battery(BATTERY *battery)
{
    (void)battery;
}

CPU *cpu_get_info(void)
{
    return NULL;
}

void free_cpu(CPU *cpu)
{
    (void)cpu;
}

GPU **gpu_get_all(int *count)
{
    if (count != NULL) {
        *count = 0;
    }
    return NULL;
}

void free_gpus(GPU **gpus, int count)
{
    (void)gpus;
    (void)count;
}

MAINBOARD *mainboard_get_info(void)
{
    return NULL;
}

void free_mainboard(MAINBOARD *mainboard)
{
    (void)mainboard;
}

Network **network_get_all(int *count)
{
    if (count != NULL) {
        *count = 0;
    }
    return NULL;
}

void free_networks(Network **networks, int count)
{
    (void)networks;
    (void)count;
}

OS *os_get_info(void)
{
    return NULL;
}

void free_os(OS *os)
{
    (void)os;
}

RAM *ram_get_info(void)
{
    return NULL;
}

void free_ram(RAM *ram)
{
    (void)ram;
}

STORAGE **storage_get_all(int *count)
{
    if (count != NULL) {
        *count = 0;
    }
    return NULL;
}

void free_storages(STORAGE **storages, int count)
{
    (void)storages;
    (void)count;
}

void display_battery(const BATTERY *battery)
{
    (void)battery;
}

void display_cpu(const CPU *cpu)
{
    (void)cpu;
}

void display_gpus(GPU **gpus, int count)
{
    (void)gpus;
    (void)count;
}

void display_mainboard(const MAINBOARD *mainboard)
{
    (void)mainboard;
}

void display_networks(Network **networks, int count)
{
    (void)networks;
    (void)count;
}

void display_os(const OS *os)
{
    (void)os;
}

void display_ram(const RAM *ram)
{
    (void)ram;
}

void display_storages(STORAGE **storages, int count)
{
    (void)storages;
    (void)count;
}
