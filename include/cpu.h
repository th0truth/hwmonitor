#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    char *vendor_id;
    char *model_name;
    char *flags;
    char *arch;
    float max_MHz;
    float min_MHz;
    float curr_temp;
    float curr_usage;
    uint16_t cpu_family;
    uint16_t model;
    uint16_t stepping;
    uint16_t total_cores;
    uint16_t total_threads;
    uint16_t online_cores;
} CPU;

typedef struct {
    uint64_t user;
    uint64_t nice;
    uint64_t system;
    uint64_t idle;
    uint64_t iowait;
    uint64_t irq;
    uint64_t softirq;
    uint64_t steal;
} CPUTimes;


CPU *cpu_get_info(void);

bool cpu_read_times(CPUTimes *out);
float cpu_usage_percent(const CPUTimes *a, const CPUTimes *b);

void free_cpu(CPU *cpu);

#ifdef __cplusplus
}
#endif