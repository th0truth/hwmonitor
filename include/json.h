#include <cJSON.h>

#include "util.h"
#include "file.h"

#include "battery.h"
#include "cpu.h"
#include "gpu.h"
#include "mainboard.h"
#include "network.h"
#include "os.h"
#include "ram.h"
#include "storage.h"

cJSON *hardware_to_json(const SystemHardware *hw);
void output_json(const Config *config, const SystemHardware *hw);

cJSON *battery_to_json_obj(const BATTERY *battery);
cJSON *cpu_to_json_obj(const CPU *cpu);
cJSON *gpu_to_json_obj(const GPU *gpu);
cJSON *mainboard_to_json_obj(const MAINBOARD *mainboard);
cJSON *network_to_json_obj(const Network *net);
cJSON *os_to_json_obj(const OS *os);
cJSON *ram_to_json_obj(const RAM *ram);
cJSON *storage_to_json_obj(const STORAGE *storage);
