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
