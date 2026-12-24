#pragma once


#include "tui/base.hpp"
#include "tui/sampler.hpp"

ftxui::Component get_dashboard(const CPUSampler &cpu_sampler, const GPUSampler &gpu_sampler,
                               const NetworkSampler &network_sampler);
