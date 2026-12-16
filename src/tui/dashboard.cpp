#include <string>

#include "tui/dashboard.hpp"
#include "cpu.h"

static
ftxui::Component cpu_panel(void)
{
    auto cpu_context = ftxui::Renderer([&] {
        CPU* cpu = cpu_get_info();

        ftxui::Element left_panel = ftxui::vbox({
            ftxui::text("Vendor"),
            ftxui::text("Model"),
            ftxui::text("Arch"),
            ftxui::text("Cores"),
            ftxui::text("Freq")
        }) | ftxui::border;

        ftxui::Element right_panel = ftxui::vbox({
            ftxui::text(cpu->vendor_id),
            ftxui::text(cpu->model_name),
            ftxui::text(cpu->arch),
            ftxui::text(
                std::to_string(cpu->total_cores) + " Physical " + "/ " +
                std::to_string(cpu->total_threads) + " Logical"
            ),
            ftxui::text(
                std::format("{:.2f} Mhz", cpu->min_MHz) + " - " +
                std::format("{:.2f} Mhz", cpu->max_MHz)
            )
        }) | ftxui::border | ftxui::flex;

        return ftxui::vbox({
            ftxui::hbox({left_panel, right_panel}) | ftxui::flex,
        });
    });

    return ftxui::Window({
        .inner = cpu_context,
        .title = "CPU",
        .left = 0,
        .top = 0,
        .width = 60,
        .height = 9,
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

