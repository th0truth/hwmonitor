#pragma once

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_NETWORKS 32

typedef struct 
{
    uint64_t rx_bytes;
    uint64_t tx_bytes;
    bool is_up;
} NetworkStats;

typedef struct {
    char *interface;
    char *driver;
    char *pci_id;
    char *pci_slot_name;
    char *pci_subsys_id;
    NetworkStats stats;
} Network;

Network *network_get_info(const char *interface);
Network **network_get_all(int *count);
bool network_read_stats(const char *interface, NetworkStats *out);
bool network_read_ipv4(const char *interface, char *buffer, size_t buf_size);
bool network_is_wireless(const char *interface);

void free_network(Network *net);
void free_networks(Network **networks, int count);

#ifdef __cplusplus
}
#endif
