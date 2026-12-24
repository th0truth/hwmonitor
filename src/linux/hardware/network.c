#include "base.h"
#include "file.h"
#include "io.h"
#include "network.h"

static
bool network_read_counter(const char *interface, const char *name, uint64_t *out)
{
    char *value = sysfs_read_attr_fmt("\n", "/sys/class/net/%s/statistics/%s", interface, name);
    if (value == NULL) {
        return false;
    }

    int n = sscanf(value, "%" SCNu64, out);
    free(value);

    return n == 1;
}

static
void network_read_stats(const char *interface, NetworkStats *out)
{
    if (interface == NULL) {
        return;
    }

    if (!network_read_counter(interface, "rx_bytes", &out->rx_bytes) ||
        !network_read_counter(interface, "tx_bytes", &out->tx_bytes)) {
        return;
    }

    char *state = sysfs_read_attr_fmt("\n", "/sys/class/net/%s/operstate", interface);
    if (state != NULL) {
        out->is_up = strcmp(state, "up") == 0;
        free(state);
    }
}

Network *network_get_info(const char *interface)
{
    if (interface == NULL) {
        return NULL;
    }

    Network *net = calloc(1, sizeof(Network));
    if (net == NULL) {
        return NULL;
    }

    net->interface = strdup(interface);
    network_read_stats(interface, &net->stats);

    /* Some interfaces might not have a 'device' link (e.g., loopback, virtual) */
    char *uevent = sysfs_read_attr_fmt("=", "/sys/class/net/%s/device/uevent", interface);
    if (uevent == NULL) {
        return net;
    }

    net->driver         = str_find_value(uevent, "DRIVER", "\n");
    net->pci_id         = str_find_value(uevent, "PCI_ID", "\n");
    net->pci_slot_name  = str_find_value(uevent, "PCI_SLOT_NAME", "\n");
    net->pci_subsys_id  = str_find_value(uevent, "PCI_SUBSYS_ID", "\n");

    free(uevent);
    return net;
}

Network **network_get_all(int *count)
{
    return (Network **)sysfs_enumerate("/sys/class/net", (sysfs_parse_fn)network_get_info, MAX_NETWORKS, count);
}

void
free_network(Network *net)
{
    if (net == NULL) {
        return;
    }
    free(net->interface);
    free(net->driver);
    free(net->pci_id);
    free(net->pci_slot_name);
    free(net->pci_subsys_id);
    free(net);
}

DEFINE_FREE_ARRAY(free_networks, Network, free_network)
