#pragma once

#include <cstddef>
#include <deque>
#include <mutex>
#include <vector>

#include "cpu.h"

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
