#pragma once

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

void free_network(Network *net);
void free_networks(Network **networks, int count);

#ifdef __cplusplus
}
#endif
