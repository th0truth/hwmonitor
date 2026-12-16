#include <string>

#include "tui/dashboard.hpp"
#include "cpu.h"

static
ftxui::Component cpu_panel(void)
{
    auto cpu_context = ftxui::Renderer([&] {
        CPU* cpu = cpu_get_info();

        return ftxui::vbox({
            ftxui::text("Model" + std::to_string(cpu->model)),
        });
    });
    
    return ftxui::Window({
        .inner = cpu_context,
        .title = "CPU",
        .left = 0,
        .top = 0,
        .width = 50,
        .height = 30,
        .resize_left = false,
        .resize_right = false,
        .resize_top = false,
        .resize_down = false
    });
}

ftxui::Component get_dashboard(void)
{
    auto window_container = ftxui::Container::Stacked({
        cpu_panel()
    });

    return ftxui::Container::Vertical({
        window_container
    });
}

