#include <string>
#include "base.h"

#include <ftxui/dom/table.hpp>

#include "tui/dashboard.hpp"
#include "cpu.h"
#include "battery.h"
#include "mainboard.h"

static
ftxui::Component cpu_panel(void)
{
    auto cpu_context = ftxui::Renderer([&] {
        CPU* cpu = cpu_get_info();

        auto left_panel = ftxui::vbox({
            ftxui::text("Vendor"),
            ftxui::text("Model"),
            ftxui::text("Arch"),
            ftxui::text("Cores"),
            ftxui::text("Freq")
        }) | ftxui::border;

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

static
ftxui::Component battery_panel(void)
{
    auto battery_context = ftxui::Renderer([&] {
        BATTERY *battery = battery_get_info();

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
        }) | ftxui::border;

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
        }) | ftxui::border | ftxui::flex;

        return ftxui::vbox({
            ftxui::hbox({left_panel, right_panel}) | ftxui::flex,
        });
    });

    return ftxui::Window({
        .inner = battery_context,
        .title = "Battery",
        .left = 62,
        .top = 0,
        .width = 32,
        .height = 17,
        .resize_left = false,
        .resize_right = false,
        .resize_top = false,
        .resize_down = false
    });
}

static ftxui::Component mainboard_panel(void)
{
    auto mainboard_context = ftxui::Renderer([] {
        MAINBOARD *mainboard = mainboard_get_info();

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

    return ftxui::Window({
        .inner = mainboard_context,
        .title = "Mainboard",
        .left = 0,
        .top = 9,
        .width = 60,
        .height = 11,
        .resize_left = false,
        .resize_right = false,
        .resize_top = false,
        .resize_down = false
    });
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

