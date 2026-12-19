#include <cstdlib>
#include <thread>
#include <chrono>

#include "tui/dashboard.hpp"

int main(void)
{
    auto dashboard = get_dashboard();
    
    auto screen = ftxui::App::Fullscreen();

    std::jthread timer([&screen](std::stop_token stop) {
        while (!stop.stop_requested()) {
            screen.PostEvent(ftxui::Event::Custom);
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    });

    screen.Loop(dashboard);

    return EXIT_SUCCESS;
}