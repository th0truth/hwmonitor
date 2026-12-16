#include "base.h"
#include "file.h"
#include "io.h"
#include "battery.h"

/* Standard Linux sysfs unit conversion factor (micro to standard) */
#define SYSFS_UNIT_CONVERSION 1000000.0

BATTERY *
battery_get_info(void)
{
    char *uevent = NULL;
    bool found = false;

    /* Search for an active battery interface (typically BAT0 to BAT5) */
    for (int i = 0; i < 5; ++i) {
        uevent = sysfs_read_attr_fmt("=", "/sys/class/power_supply/BAT%d/uevent", i);

        if (uevent != NULL) {
            found = true;
            break;
        }
    }

    if (!found) {
        return NULL;
    }

    BATTERY *battery = calloc(1, sizeof(*battery));
    if (battery == NULL) {
        free(uevent);
        return NULL;
    }

    /* Parse numeric values and convert from micro-units to standard units */
    battery->capacity           = str_parse_value(uevent, "POWER_SUPPLY_CAPACITY", "\n");
    battery->voltage_min_design = str_parse_value(uevent, "POWER_SUPPLY_VOLTAGE_MIN_DESIGN", "\n") / SYSFS_UNIT_CONVERSION;
    battery->voltage_now        = str_parse_value(uevent, "POWER_SUPPLY_VOLTAGE_NOW", "\n") / SYSFS_UNIT_CONVERSION;
    battery->energy_full_design = str_parse_value(uevent, "POWER_SUPPLY_ENERGY_FULL_DESIGN", "\n") / SYSFS_UNIT_CONVERSION;
    battery->energy_full        = str_parse_value(uevent, "POWER_SUPPLY_ENERGY_FULL", "\n") / SYSFS_UNIT_CONVERSION;
    battery->energy_now         = str_parse_value(uevent, "POWER_SUPPLY_ENERGY_NOW", "\n") / SYSFS_UNIT_CONVERSION;

    /* Parse string values for vendor and state */
    battery->supply_name    = str_find_value(uevent, "POWER_SUPPLY_NAME", "\n");
    battery->supply_type    = str_find_value(uevent, "POWER_SUPPLY_TYPE", "\n");
    battery->capacity_level = str_find_value(uevent, "POWER_SUPPLY_CAPACITY_LEVEL", "\n");
    battery->status         = str_find_value(uevent, "POWER_SUPPLY_STATUS", "\n");
    battery->technology     = str_find_value(uevent, "POWER_SUPPLY_TECHNOLOGY", "\n");
    battery->model_name     = str_find_value(uevent, "POWER_SUPPLY_MODEL_NAME", "\n");
    battery->manufacturer   = str_find_value(uevent, "POWER_SUPPLY_MANUFACTURER", "\n");
    battery->serial         = str_find_value(uevent, "POWER_SUPPLY_SERIAL_NUMBER", "\n");

    free(uevent);
    return battery;
}

void
free_battery(BATTERY *battery)
{
    if (battery == NULL) {
        return;
    }

    free(battery->supply_name);
    free(battery->supply_type);
    free(battery->capacity_level);
    free(battery->status);
    free(battery->technology);
    free(battery->model_name);
    free(battery->manufacturer);
    free(battery->serial);
    free(battery);
}
