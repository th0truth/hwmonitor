#pragma once

#include <chrono>
#include <cstddef>
#include <deque>
#include <string>
#include <mutex>
#include <vector>

#include "cpu.h"
#include "gpu.h"
#include "network.h"

struct GPUSnapshot {
    std::string name;
    std::string driver;
    std::string slot;
    GPUStats stats{-1, -1, -1, -1.0f};
};

struct NetworkSnapshot {
    std::string name;
    std::string driver;
    std::string ipv4;
    bool is_wireless = false;
    bool is_up = false;
    double rx_rate = -1.0;
    double tx_rate = -1.0;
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

class NetworkSampler
{
public:
    NetworkSampler();

    void sample(void);
    std::vector<NetworkSnapshot> latest() const;

private:
    struct Entry {
        NetworkSnapshot snapshot;
        NetworkStats prev{};
        std::chrono::steady_clock::time_point prev_time{};
        bool have_prev = false;
    };

    mutable std::mutex mutex_;
    std::vector<Entry> entries_;
};
