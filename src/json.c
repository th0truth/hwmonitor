#include "json.h"

cJSON *hardware_to_json(const SystemHardware *hw)
{
    cJSON *json_obj = cJSON_CreateObject();
    
    if (hw == NULL || json_obj == NULL) {
        return NULL;
    }

    if (hw->battery != NULL) {
        cJSON_AddItemToObject(json_obj, "battery", battery_to_json_obj(hw->battery));
    }

    if (hw->cpu != NULL) {
        cJSON_AddItemToObject(json_obj, "cpu", cpu_to_json_obj(hw->cpu));
    }

    if (hw->mainboard != NULL) {
        cJSON_AddItemToObject(json_obj, "mainboard", mainboard_to_json_obj(hw->mainboard));
    }

    if (hw->os != NULL) {
        cJSON_AddItemToObject(json_obj, "os", os_to_json_obj(hw->os));
    }

    if (hw->ram != NULL) {
        cJSON_AddItemToObject(json_obj, "ram", ram_to_json_obj(hw->ram));
    }

    if (hw->gpus != NULL && hw->gpu_count > 0) {
        cJSON *list = cJSON_CreateArray();
        for (int i = 0; i < hw->gpu_count; ++i) {
            cJSON_AddItemToArray(list, gpu_to_json_obj(hw->gpus[i]));
        }
        cJSON_AddItemToObject(json_obj, "gpus", list);
    }

    if (hw->networks != NULL && hw->network_count > 0) {
        cJSON *list = cJSON_CreateArray();
        for (int i = 0; i < hw->network_count; ++i) {
            cJSON_AddItemToArray(list, network_to_json_obj(hw->networks[i]));
        }
        cJSON_AddItemToObject(json_obj, "networks", list);
    }

    if (hw->storages != NULL && hw->storage_count > 0) {
        cJSON *list = cJSON_CreateArray();
        for (int i = 0; i < hw->storage_count; ++i) {
            cJSON_AddItemToArray(list, storage_to_json_obj(hw->storages[i]));
        }
        cJSON_AddItemToObject(json_obj, "storages", list);
    }
    
    return json_obj;
}

void output_json(const Config *config, const SystemHardware *hw)
{
    cJSON *json_obj = hardware_to_json(hw); 
    if (json_obj == NULL) {
        return;
    }

    char *json_str = cJSON_Print(json_obj);
    if (json_str != NULL) {
        if (config->output_file != NULL) {
            if (file_write_string(config->output_file, json_str)) {
                printf("Success: Hardware report saved to '%s'\n", config->output_file);
            }
        } else {
            printf("%s\n", json_str);
        }
        free(json_str);
    }

    
    cJSON_Delete(json_obj);
}

cJSON *battery_to_json_obj(const BATTERY *battery)
{
    cJSON *obj = cJSON_CreateObject();
    if (battery == NULL) {
        return obj;
    }

    cJSON_AddNumberToObject(obj, "capacity_percent", battery->capacity);
    cJSON_AddNumberToObject(obj, "voltage_now", battery->voltage_now);
    cJSON_AddNumberToObject(obj, "voltage_min_design", battery->voltage_min_design);
    cJSON_AddNumberToObject(obj, "energy_now", battery->energy_now);
    cJSON_AddNumberToObject(obj, "energy_full", battery->energy_full);
    cJSON_AddNumberToObject(obj, "energy_full_design", battery->energy_full_design);

    cJSON_AddStringToObject(obj, "name", STR_OR_UNK(battery->supply_name));
    cJSON_AddStringToObject(obj, "type", STR_OR_UNK(battery->supply_type));
    cJSON_AddStringToObject(obj, "status", STR_OR_UNK(battery->status));
    cJSON_AddStringToObject(obj, "capacity_level", STR_OR_UNK(battery->capacity_level));
    cJSON_AddStringToObject(obj, "technology", STR_OR_UNK(battery->technology));
    cJSON_AddStringToObject(obj, "model_name", STR_OR_UNK(battery->model_name));
    cJSON_AddStringToObject(obj, "manufacturer", STR_OR_UNK(battery->manufacturer));
    cJSON_AddStringToObject(obj, "serial_number", STR_OR_UNK(battery->serial));

    return obj;
}

cJSON *cpu_to_json_obj(const CPU *cpu)
{
    cJSON *obj = cJSON_CreateObject();
    if (cpu == NULL) {
        return obj;
    }

    cJSON_AddStringToObject(obj, "vendor", STR_OR_UNK(cpu->vendor_id));
    cJSON_AddStringToObject(obj, "model_name", STR_OR_UNK(cpu->model_name));
    cJSON_AddStringToObject(obj, "flags", STR_OR_UNK(cpu->flags));
    cJSON_AddStringToObject(obj, "arch", STR_OR_UNK(cpu->arch));

    cJSON_AddNumberToObject(obj, "max_freq_mhz", cpu->max_MHz);
    cJSON_AddNumberToObject(obj, "min_freq_mhz", cpu->min_MHz);

    cJSON_AddNumberToObject(obj, "cpu_usage", cpu->curr_usage);
    
    cJSON_AddNumberToObject(obj, "cpu_family", cpu->cpu_family);
    cJSON_AddNumberToObject(obj, "model", cpu->model);
    cJSON_AddNumberToObject(obj, "stepping", cpu->stepping);

    cJSON_AddNumberToObject(obj, "total_cores", cpu->total_cores);
    cJSON_AddNumberToObject(obj, "total_threads", cpu->total_threads);
    cJSON_AddNumberToObject(obj, "online_cores", cpu->online_cores);

    return obj;
}

cJSON *gpu_to_json_obj(const GPU *gpu)
{
    cJSON *obj = cJSON_CreateObject();
    if (gpu == NULL) {
        return obj;
    }

    cJSON_AddStringToObject(obj, "vendor", STR_OR_UNK(gpu->vendor));
    cJSON_AddStringToObject(obj, "model", STR_OR_UNK(gpu->model));
    cJSON_AddStringToObject(obj, "driver", STR_OR_UNK(gpu->driver));
    cJSON_AddStringToObject(obj, "pci_id", STR_OR_UNK(gpu->pci_id));
    cJSON_AddStringToObject(obj, "kernel_version", STR_OR_UNK(gpu->kernel_version));
    cJSON_AddStringToObject(obj, "uuid", STR_OR_UNK(gpu->uuid));

    if (gpu->vram_total > 0) {
        cJSON_AddNumberToObject(obj, "vram_total_bytes", gpu->vram_total);
        cJSON_AddNumberToObject(obj, "vram_used_bytes", gpu->vram_used);
    }

    if (gpu->stats.temp_c >= 0) {
        cJSON_AddNumberToObject(obj, "temp_c", gpu->stats.temp_c);
    }

    if (gpu->stats.load_pct >= 0) {
        cJSON_AddNumberToObject(obj, "load_percent", gpu->stats.load_pct);
    }

    if (gpu->stats.power_w >= 0) {
        cJSON_AddNumberToObject(obj, "power_w", gpu->stats.power_w);
    }

    if (gpu->stats.clock_mhz >= 0) {
        cJSON_AddNumberToObject(obj, "core_clock_mhz", gpu->stats.clock_mhz);
    }

    return obj;
}

cJSON *mainboard_to_json_obj(const MAINBOARD *mainboard)
{
    cJSON *obj = cJSON_CreateObject();
    if (mainboard == NULL) {
        return obj;
    }

    cJSON_AddStringToObject(obj, "sys_vendor", STR_OR_UNK(mainboard->sys_vendor));
    cJSON_AddStringToObject(obj, "product_name", STR_OR_UNK(mainboard->product_name));
    cJSON_AddStringToObject(obj, "product_family", STR_OR_UNK(mainboard->product_family));
    cJSON_AddStringToObject(obj, "product_sku", STR_OR_UNK(mainboard->product_sku));
    cJSON_AddStringToObject(obj, "board_vendor", STR_OR_UNK(mainboard->board_vendor));
    cJSON_AddStringToObject(obj, "board_name", STR_OR_UNK(mainboard->board_name));
    cJSON_AddStringToObject(obj, "serial", STR_OR_UNK(mainboard->serial));

    return obj;
}

cJSON *network_to_json_obj(const Network *net)
{
    cJSON *obj = cJSON_CreateObject();
    if (net == NULL) {
        return obj;
    }

    cJSON_AddStringToObject(obj, "interface", STR_OR_UNK(net->interface));
    cJSON_AddStringToObject(obj, "driver", STR_OR_UNK(net->driver));
    cJSON_AddStringToObject(obj, "pci_id", STR_OR_UNK(net->pci_id));
    cJSON_AddStringToObject(obj, "pci_slot_name", STR_OR_UNK(net->pci_slot_name));
    cJSON_AddStringToObject(obj, "pci_subsys_id", STR_OR_UNK(net->pci_subsys_id));

    return obj;
}

cJSON *os_to_json_obj(const OS *os)
{
    cJSON *obj = cJSON_CreateObject();
    if (os == NULL) {
        return obj;
    }

    cJSON_AddStringToObject(obj, "name", STR_OR_UNK(os->name));
    cJSON_AddStringToObject(obj, "version_id", STR_OR_UNK(os->version_id));
    cJSON_AddStringToObject(obj, "build_id", STR_OR_UNK(os->build_id));
    cJSON_AddStringToObject(obj, "release_type", STR_OR_UNK(os->release_type));
    cJSON_AddStringToObject(obj, "id", STR_OR_UNK(os->id));
    cJSON_AddStringToObject(obj, "de_variant", STR_OR_UNK(os->de));
    cJSON_AddStringToObject(obj, "de_id", STR_OR_UNK(os->de_id));

    return obj;
}

cJSON *ram_to_json_obj(const RAM *ram)
{
    cJSON *obj = cJSON_CreateObject();
    if (ram == NULL) {
        return obj;
    }

    cJSON_AddNumberToObject(obj, "total", ram->total);
    cJSON_AddNumberToObject(obj, "free", ram->free);
    cJSON_AddNumberToObject(obj, "available", ram->available);
    cJSON_AddNumberToObject(obj, "buffers", ram->buffers);
    cJSON_AddNumberToObject(obj, "cached", ram->cached);
    cJSON_AddNumberToObject(obj, "swap_total", ram->swap_total);
    cJSON_AddNumberToObject(obj, "swap_free", ram->swap_free);
    cJSON_AddNumberToObject(obj, "zswap", ram->zswap);
    cJSON_AddNumberToObject(obj, "zswapped", ram->zswapped);
    cJSON_AddNumberToObject(obj, "dirty", ram->dirty);
    cJSON_AddNumberToObject(obj, "per_cpu", ram->per_cpu);

    return obj;
}

cJSON *storage_to_json_obj(const STORAGE *storage)
{
    cJSON *obj = cJSON_CreateObject();
    if (storage == NULL) {
        return obj;
    }

    cJSON_AddStringToObject(obj, "device", STR_OR_UNK(storage->device));
    cJSON_AddNumberToObject(obj, "size_bytes", storage->size_bytes);
    cJSON_AddBoolToObject(obj, "removable", storage->removable);
    cJSON_AddStringToObject(obj, "model", STR_OR_UNK(storage->model));
    cJSON_AddStringToObject(obj, "serial", STR_OR_UNK(storage->serial));
    cJSON_AddStringToObject(obj, "pci_slot_name", STR_OR_UNK(storage->pci_slot_name));
    cJSON_AddStringToObject(obj, "uuid", STR_OR_UNK(storage->uuid));

    return obj;
}

