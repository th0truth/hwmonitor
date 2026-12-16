#include "base.h"
#include "file.h"
#include "io.h"
#include "mainboard.h"

MAINBOARD *
mainboard_get_info(void)
{
    MAINBOARD *mainboard = calloc(1, sizeof(MAINBOARD));
    if (mainboard == NULL) {
        return NULL;
    }

    /* Note: some of these (especially serial) may require root permissions.
     * file_read_stripped will safely return NULL if permission is denied.
     */
    mainboard->sys_vendor     = file_read_stripped("/sys/class/dmi/id/sys_vendor", "\n", false);
    mainboard->product_name   = file_read_stripped("/sys/class/dmi/id/product_name", "\n", false);
    mainboard->product_family = file_read_stripped("/sys/class/dmi/id/product_family", "\n", false);
    mainboard->product_sku    = file_read_stripped("/sys/class/dmi/id/product_sku", "\n", false);
    mainboard->board_vendor   = file_read_stripped("/sys/class/dmi/id/board_vendor", "\n", false);
    mainboard->board_name     = file_read_stripped("/sys/class/dmi/id/board_name", "\n", false);
    mainboard->serial         = file_read_stripped("/sys/class/dmi/id/product_serial", "\n", false);

    return mainboard;
}

void
free_mainboard(MAINBOARD *mainboard)
{
    if (mainboard == NULL) {
        return;
    }
    free(mainboard->sys_vendor);
    free(mainboard->product_name);
    free(mainboard->product_family);
    free(mainboard->product_sku);
    free(mainboard->board_vendor);
    free(mainboard->board_name);
    free(mainboard->serial);
    free(mainboard);
}
