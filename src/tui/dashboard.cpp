#include <string>
#include <format>
#include "base.h"

#include <ftxui/dom/table.hpp>

#include "tui/dashboard.hpp"

#include "cpu.h"
#include "battery.h"
#include "mainboard.h"
#include "ram.h"

#include "util.h"

inline
ftxui::Component make_window(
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
        .resize_down = false,
        .render = [](const ftxui::WindowRenderState &state) {
            return ftxui::dbox({
                state.inner | ftxui::borderStyled(ftxui::ROUNDED, ftxui::Color::Cyan),
                ftxui::vbox({
                    ftxui::hbox({
                        ftxui::emptyElement() | ftxui::size(ftxui::WIDTH, ftxui::EQUAL, 1),
                        ftxui::text(state.title) | ftxui::bold | ftxui::color(ftxui::Color::Cyan)
                    }),
                }),
            }) | ftxui::clear_under;
        }
    });
}

inline
ftxui::Element make_panel( ftxui::Element left_panel, ftxui::Element right_panel)
{
    return ftxui::hbox({
        left_panel  | ftxui::color(ftxui::Color::GrayLight)
                    | ftxui::borderStyled(ftxui::ROUNDED, ftxui::Color::GrayLight)
                    | ftxui::flex,
        right_panel | ftxui::bold
                    | ftxui::borderStyled(ftxui::ROUNDED, ftxui::Color::GrayLight)
                    | ftxui::flex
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
            ftxui::text(STR_OR_UNK(cpu->vendor_id)),
            ftxui::text(STR_OR_UNK(cpu->model_name)),
            ftxui::text(STR_OR_UNK(cpu->arch)),
            ftxui::text(
                std::to_string(cpu->total_cores)    + " Physical " + "/ " +
                std::to_string(cpu->total_threads)  + " Logical"
            ),
            ftxui::text(
                std::format("{:.2f} Mhz", cpu->min_MHz) + " - " +
                std::format("{:.2f} Mhz", cpu->max_MHz)
            )
        }) | ftxui::flex;
        
        free_cpu(cpu);

        return make_panel(left_panel, right_panel);
    });

    return make_window(cpu_context, "CPU", 0, 0, 60, 9);
}

static
ftxui::Component ram_panel(void)
{
    auto ram_context = ftxui::Renderer([] {
        RAM *ram = ram_get_info();
        if (ram == nullptr) {
            return ftxui::text("RAM information unavailable")
                | ftxui::color(ftxui::Color::Red)
                | ftxui::center;
        }

        char total_str[32];
        char free_str[32];
        char used_str[32];
        char available_str[32];

        char swap_total_str[32];
        char swap_free_str[32];
        char swap_used_str[32];

        format_size("GiB", ram->total * 1024ULL, total_str, sizeof(total_str));
        format_size("GiB", ram->free * 1024ULL, free_str, sizeof(free_str));
        format_size("GiB", ram->used * 1024ULL, used_str, sizeof(used_str));
        format_size("GiB", ram->available * 1024ULL, available_str, sizeof(available_str));

        format_size("GiB", ram->swap_total * 1024ULL, swap_total_str, sizeof(swap_total_str));
        format_size("GiB", ram->swap_free * 1024ULL, swap_free_str, sizeof(swap_free_str));
        format_size("GiB", ram->swap_used * 1024ULL, swap_used_str, sizeof(swap_used_str));

        auto left_panel = ftxui::vbox({
            ftxui::text("Total"),
            ftxui::text("Free"),
            ftxui::text("Used"),
            ftxui::text("Available"),
            ftxui::text("Swap Total"),
            ftxui::text("Swap Free"),
            ftxui::text("Swap Used")
        });
        
        auto right_panel = ftxui::vbox({
            ftxui::text(total_str),
            ftxui::text(free_str),
            ftxui::text(used_str),
            ftxui::text(available_str),
            ftxui::text(swap_total_str),
            ftxui::text(swap_free_str),
            ftxui::text(swap_used_str)
        }) | ftxui::center;

        free_ram(ram);

        return make_panel(left_panel, right_panel);
    });

    return make_window(ram_context, "RAM", 62, 0, 32, 11);
}

static
ftxui::Component mainboard_panel(void)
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
            ftxui::text(STR_OR_UNK(mainboard->sys_vendor)),
            ftxui::text(STR_OR_UNK(mainboard->product_name)),
            ftxui::text(STR_OR_UNK(mainboard->product_family)),
            ftxui::text(STR_OR_UNK(mainboard->product_sku)),
            ftxui::text(STR_OR_UNK(mainboard->board_vendor)),
            ftxui::text(STR_OR_UNK(mainboard->board_name)),
            ftxui::text(STR_OR_UNK(mainboard->serial))
        });

        free_mainboard(mainboard);

        return make_panel(left_panel, right_panel);
    });

    return make_window(mainboard_context, "MAINBOARD", 0, 9, 60, 11);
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
        
        auto capacity_color = ftxui::Color::Red;

        if (battery->capacity >= 80) {
            capacity_color = ftxui::Color::Green;
        } else if (battery->capacity >= 20) {
            capacity_color = ftxui::Color::Yellow;
        }

        auto right_panel = ftxui::vbox({
            ftxui::text(std::to_string(battery->capacity)           + "%")
                | ftxui::color(capacity_color),
            ftxui::text(STR_OR_UNK(battery->status)),
            ftxui::text(STR_OR_UNK(battery->capacity_level)),
            ftxui::text(STR_OR_UNK(battery->technology)),
            ftxui::text(STR_OR_UNK(battery->supply_name)),
            ftxui::text(STR_OR_UNK(battery->supply_type)),
            ftxui::text(STR_OR_UNK(battery->manufacturer)),
            ftxui::text(STR_OR_UNK(battery->model_name)),
            ftxui::text(STR_OR_UNK(battery->serial)),
            ftxui::text(std::to_string(battery->voltage_min_design) + " V"),
            ftxui::text(std::to_string(battery->voltage_now)        + " V"),
            ftxui::text(std::to_string(battery->energy_full)        + " Wh"),
            ftxui::text(std::to_string(battery->energy_now)         + " Wh")
        }) | ftxui::flex;

        free_battery(battery);

        return make_panel(left_panel, right_panel);
    });

    return make_window(battery_context, "BATTERY", 62, 11, 32, 17);
}

ftxui::Component get_dashboard(void)
{
    auto window_container = ftxui::Container::Stacked({
        cpu_panel(),
        ram_panel(),
        mainboard_panel(),
        battery_panel(),
    });

    return ftxui::Container::Vertical({
        window_container,
    });
}

