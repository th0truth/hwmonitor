#include <string>
#include "base.h"

#include <ftxui/dom/table.hpp>

#include "tui/dashboard.hpp"
#include "cpu.h"
#include "battery.h"
#include "mainboard.h"

inline ftxui::Component make_window(
    ftxui::Component inner, std::string title,
    int left, int top, int width, int height
)
{
    return ftxui::Window({
        .inner = std::move(inner),
        .title = std::move(title),
        .left = left,
        .top = top,
        .width = width,
        .height = height,
        .resize_left = false,
        .resize_right = false,
        .resize_top = false,
        .resize_down = false
    });
}

static
ftxui::Component cpu_panel(void)
{
    auto cpu_context = ftxui::Renderer([] {
        CPU* cpu = cpu_get_info();

        if (cpu == nullptr) {
            return ftxui::text("CPU information unavailable")
                | ftxui::color(ftxui::Color::Red)
                | ftxui::center;
        }

        auto left_panel = ftxui::vbox({
            ftxui::text("Vendor"),
            ftxui::text("Model"),
            ftxui::text("Arch"),
            ftxui::text("Cores"),
            ftxui::text("Freq")
        });

        auto right_panel = ftxui::vbox({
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
        }) | ftxui::flex;

        return ftxui::hbox({
            left_panel | ftxui::border | ftxui::flex,
            right_panel | ftxui::border | ftxui::flex,
        });
    });

    return make_window(cpu_context, "CPU", 0, 0, 60, 9);
}

static
ftxui::Component battery_panel(void)
{
    auto battery_context = ftxui::Renderer([] {
        BATTERY *battery = battery_get_info();

        if (battery == nullptr) {
            return ftxui::text("Battery information unavailable")
                | ftxui::color(ftxui::Color::Red)
                | ftxui::center;
        }

        auto left_panel = ftxui::vbox({
            ftxui::text("Capacity"),
            ftxui::text("Status"),
            ftxui::text("Level"),
            ftxui::text("Technology"),
            ftxui::text("Supply Name"),
            ftxui::text("Supply Type"),
            ftxui::text("Manufacturer"),
            ftxui::text("Model"),
            ftxui::text("Serial"),
            ftxui::text("Vol. Min"),
            ftxui::text("Vol. Now"),
            ftxui::text("Energy Full"),
            ftxui::text("Energy Now")
        });

        auto right_panel = ftxui::vbox({
            ftxui::text(std::to_string(battery->capacity) + "%"),
            ftxui::text(battery->status),
            ftxui::text(battery->capacity_level),
            ftxui::text(battery->technology),
            ftxui::text(battery->supply_name),
            ftxui::text(battery->supply_type),
            ftxui::text(battery->manufacturer),
            ftxui::text(battery->model_name),
            ftxui::text(battery->serial),
            ftxui::text(std::to_string(battery->voltage_min_design) + " V"),
            ftxui::text(std::to_string(battery->voltage_now) + " V"),
            ftxui::text(std::to_string(battery->energy_full) + " Wh"),
            ftxui::text(std::to_string(battery->energy_now) + " Wh")
        }) | ftxui::flex;

        return ftxui::hbox({
            left_panel | ftxui::border | ftxui::flex,
            right_panel | ftxui::border | ftxui::flex,
        });
    });

    return make_window(battery_context, "BATTERY", 62, 0, 32, 17);
}

static ftxui::Component mainboard_panel(void)
{
    auto mainboard_context = ftxui::Renderer([] {
        MAINBOARD *mainboard = mainboard_get_info();

        if (mainboard == nullptr) {
            return ftxui::text("Mainboard information unavailable")
                | ftxui::color(ftxui::Color::Red)
                | ftxui::center;
        }

        auto left_panel = ftxui::vbox({
            ftxui::text("Vendor"),
            ftxui::text("Name"),
            ftxui::text("Family"),
            ftxui::text("SKU"),
            ftxui::text("Board Vendor"),
            ftxui::text("Board Name"),
            ftxui::text("Serial"),
        });

        auto right_panel = ftxui::vbox({
            ftxui::text(mainboard->sys_vendor),
            ftxui::text(mainboard->product_name),
            ftxui::text(mainboard->product_family),
            ftxui::text(mainboard->product_sku),
            ftxui::text(mainboard->board_vendor),
            ftxui::text(mainboard->board_name),
            ftxui::text(STR_OR_UNK(mainboard->serial))
        });

        return ftxui::hbox({
            left_panel | ftxui::border | ftxui::flex,
            right_panel | ftxui::border | ftxui::flex,
        });
    });

    return make_window(mainboard_context, "MAINBOARD", 0, 9, 60, 11);
}
ftxui::Component get_dashboard(void)
{
    auto window_container = ftxui::Container::Stacked({
        cpu_panel(),
        battery_panel(),
        mainboard_panel()
    });

    return ftxui::Container::Vertical({
        window_container,
    });
}

