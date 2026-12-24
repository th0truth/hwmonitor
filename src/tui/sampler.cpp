#include "tui/sampler.hpp"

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
