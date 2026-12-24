#include "tui/sampler.hpp"

#include <netinet/in.h>

void CPUSampler::sample(void)
{
    CPUTimes curr{};
    if (!cpu_read_times(&curr)) {
        return;
    }

    if (have_prev_) {
        float pct = cpu_usage_percent(&prev_, &curr);
        if (pct >= 0.0f) {
            std::lock_guard lock_mutex(mutex_);
            values_.push_back(pct);
            if (values_.size() > MAX_SAMPLES) {
                values_.pop_front();
            }
        }
    }

    prev_ = curr;
    have_prev_ = true;
}

std::vector<float> CPUSampler::history() const
{
    std::lock_guard lock(mutex_);
    return {values_.begin(), values_.end()};
}

GPUSampler::GPUSampler()
{
    int count = 0;
    GPU **gpus = gpu_get_all(&count);

    for (int i = 0; gpus != nullptr && i < count; ++i)
    {
        GPUSnapshot snap;
        snap.name   = gpus[i]->model         ? gpus[i]->model         : "Unknown GPU";
        snap.driver = gpus[i]->driver        ? gpus[i]->driver        : "";
        snap.slot   = gpus[i]->pci_slot_name ? gpus[i]->pci_slot_name : "";
        gpus_.push_back(std::move(snap));
    }

    nvml_open();
    free_gpus(gpus, count);
}

GPUSampler::~GPUSampler()
{
    nvml_close();
}

void GPUSampler::sample()
{
    for (auto &gpu : gpus_) {
        GPUStats stats;
        nvidia_read_stats(gpu.slot.c_str(), &stats);

        std::lock_guard lock(mutex_);
        gpu.stats = stats;
    }
}

std::vector<GPUSnapshot> GPUSampler::latest() const
{
    std::lock_guard lock(mutex_);
    return gpus_;
}

NetworkSampler::NetworkSampler()
{
    int count = 0;
    Network **networks = network_get_all(&count);

    for (int i = 0; networks != nullptr && i < count; ++i) {
        /* Virtual interfaces (loopback, bridges) have no device driver */
        if (networks[i]->interface == nullptr || networks[i]->driver == nullptr) {
            continue;
        }

        Entry entry;
        entry.snapshot.name   = networks[i]->interface;
        entry.snapshot.driver = networks[i]->driver;
        entry.snapshot.is_wireless = network_is_wireless(networks[i]->interface);
        entries_.push_back(std::move(entry));
    }

    free_networks(networks, count);
}

void NetworkSampler::sample(void)
{
    for (auto &entry : entries_) {
        NetworkStats curr{};
        const bool ok = network_read_stats(entry.snapshot.name.c_str(), &curr);
        const auto now = std::chrono::steady_clock::now();

        /* Read every time, since the address can change while running */
        char ipv4[INET_ADDRSTRLEN] = "";
        network_read_ipv4(entry.snapshot.name.c_str(), ipv4, sizeof(ipv4));

        double rx_rate = -1.0;
        double tx_rate = -1.0;

        /* Counters go backwards when the interface is reset, so skip that sample */
        if (ok && entry.have_prev &&
            curr.rx_bytes >= entry.prev.rx_bytes &&
            curr.tx_bytes >= entry.prev.tx_bytes) {
            const double seconds = std::chrono::duration<double>(now - entry.prev_time).count();
            if (seconds > 0.0) {
                rx_rate = (curr.rx_bytes - entry.prev.rx_bytes) / seconds;
                tx_rate = (curr.tx_bytes - entry.prev.tx_bytes) / seconds;
            }
        }

        {
            std::lock_guard lock(mutex_);
            entry.snapshot.ipv4    = ipv4;
            entry.snapshot.is_up   = ok && curr.is_up;
            entry.snapshot.rx_rate = rx_rate;
            entry.snapshot.tx_rate = tx_rate;
        }

        entry.prev = curr;
        entry.prev_time = now;
        entry.have_prev = ok;
    }
}

std::vector<NetworkSnapshot> NetworkSampler::latest() const
{
    std::lock_guard lock(mutex_);

    std::vector<NetworkSnapshot> snapshots;
    snapshots.reserve(entries_.size());
    for (const auto &entry : entries_) {
        snapshots.push_back(entry.snapshot);
    }

    return snapshots;
}
