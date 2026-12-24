#include "base.h"
#include "file.h"
#include "io.h"
#include "network.h"

#include <arpa/inet.h>
#include <ifaddrs.h>
#include <netinet/in.h>
#include <unistd.h>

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

bool network_read_stats(const char *interface, NetworkStats *out)
{
    if (interface == NULL || out == NULL) {
        return false;
    }

    if (!network_read_counter(interface, "rx_bytes", &out->rx_bytes) ||
        !network_read_counter(interface, "tx_bytes", &out->tx_bytes)) {
        return false;
    }

    out->is_up = false;

    char *state = sysfs_read_attr_fmt("\n", "/sys/class/net/%s/operstate", interface);
    if (state != NULL) {
        out->is_up = strcmp(state, "up") == 0;
        free(state);
    }

    return true;
}

bool network_read_ipv4(const char *interface, char *buffer, size_t buf_size)
{
    if (interface == NULL || buffer == NULL) {
        return false;
    }

    struct ifaddrs *addrs = NULL;
    if (getifaddrs(&addrs) != 0) {
        return false;
    }

    bool found = false;
    for (struct ifaddrs *it = addrs; it != NULL; it = it->ifa_next) {
        /* ifa_addr is NULL for interfaces without an address */
        if (it->ifa_addr == NULL || it->ifa_addr->sa_family != AF_INET ||
            strcmp(it->ifa_name, interface) != 0) {
            continue;
        }

        const struct sockaddr_in *addr = (const struct sockaddr_in *)it->ifa_addr;
        found = inet_ntop(AF_INET, &addr->sin_addr, buffer, buf_size) != NULL;
        break;
    }

    freeifaddrs(addrs);
    return found;
}

bool network_is_wireless(const char *interface)
{
    if (interface == NULL) {
        return false;
    }

    char path[BUFFER_SIZE];
    snprintf(path, sizeof(path), "/sys/class/net/%s/wireless", interface);

    return access(path, F_OK) == 0;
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
