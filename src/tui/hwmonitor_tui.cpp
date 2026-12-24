#include <cstdlib>
#include <thread>
#include <chrono>

#include "tui/dashboard.hpp"
#include "tui/sampler.hpp"

int main(void)
{
    CPUSampler cpu_sampler;
    GPUSampler gpu_sampler;
    NetworkSampler network_sampler;

    auto dashboard = get_dashboard(cpu_sampler, gpu_sampler, network_sampler);
    
    auto screen = ftxui::App::Fullscreen();

    std::jthread timer([&screen, &cpu_sampler, &gpu_sampler, &network_sampler](std::stop_token stop) {
        while (!stop.stop_requested()) {
            cpu_sampler.sample();
            gpu_sampler.sample();
            network_sampler.sample();
            screen.PostEvent(ftxui::Event::Custom);
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    });

    screen.Loop(dashboard);

    return EXIT_SUCCESS;
}