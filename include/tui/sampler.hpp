#pragma once

#include <cstddef>
#include <deque>
#include <string>
#include <mutex>
#include <vector>

#include "cpu.h"
#include "gpu.h"

struct GPUSnapshot {
    std::string name;
    std::string driver;
    std::string slot;
    GPUStats stats{-1, -1, -1, -1.0f};
};

class CPUSampler
{
public:
    void sample(void);
    std::vector<float> history() const;

private:
    static constexpr std::size_t MAX_SAMPLES = 600;

    mutable std::mutex mutex_;
    std::deque<float> values_;
    CPUTimes prev_{};
    bool have_prev_ = false;
};

class GPUSampler
{
public:
    GPUSampler();
    ~GPUSampler();

    GPUSampler(const GPUSampler &) = delete;
    GPUSampler &operator = (const GPUSampler &) = delete;

    void sample(void);
    std::vector<GPUSnapshot> latest() const;

private:
    mutable std::mutex mutex_;
    std::vector<GPUSnapshot> gpus_;
};
