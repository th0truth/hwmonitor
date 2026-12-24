#include <algorithm>
#include <cmath>
#include <string>
#include <format>
#include "base.h"

#include <ftxui/dom/table.hpp>

#include "tui/dashboard.hpp"
#include "tui/sampler.hpp"
#include "tui/util.hpp"

#include "cpu.h"
#include "gpu.h"
#include "battery.h"
#include "mainboard.h"
#include "ram.h"
#include "os.h"

#include "util.h"

static
ftxui::Component cpu_panel(void)
{
    auto context = ftxui::Renderer([] {
        CPU* cpu = cpu_get_info();
        if (cpu == nullptr) {
            return warning("CPU information unavailable");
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

    return make_window(context, "CPU");
}

static
ftxui::Component cpu_usage_panel(const CPUSampler &sampler)
{
    auto context = ftxui::Renderer([&sampler] {
        const auto values = sampler.history();
        if (values.empty()) {
            return ftxui::text("Collecting data...") | ftxui::center;
        }
        
        const auto [min, max] = std::minmax_element(values.begin(), values.end());
        const float scale = std::clamp(std::ceil(*max / 10.0f) * 10.0f, 10.0f, 100.0f);

        auto plot = ftxui::graph([values, scale](int width, int height) {
            std::vector<int> out(width, -1);
            const int count = std::min<int>(width, values.size());

            for (int i = 0; i < count; ++i) {
                const float pct = values[values.size() - count + i];
                out[width - count + i] = std::lround(pct / scale * height);
            }

            return out;
        });

        return ftxui::vbox({
            plot | ftxui::color(ACCENT)
                 | ftxui::size(ftxui::HEIGHT, ftxui::EQUAL, 10),
            ftxui::text(std::format("Now {:.0f}%  Min {:.0f}%  Max {:.0f}%",
                values.back(), *min, *max)),
        });
    });

    return make_window(context, "CPU USAGE");
}


static
ftxui::Component ram_panel(void)
{
    auto context = ftxui::Renderer([] {
        RAM *ram = ram_get_info();
        if (ram == nullptr) {
            return warning("RAM information unavailable");
        }

        char total_str[32];
        char free_str[32];
        char used_str[32];
        char available_str[32];

        char swap_total_str[32];

        format_size("GiB", ram->total * 1024ULL, total_str, sizeof(total_str));
        format_size("GiB", ram->free * 1024ULL, free_str, sizeof(free_str));
        format_size("GiB", ram->used * 1024ULL, used_str, sizeof(used_str));
        format_size("GiB", ram->available * 1024ULL, available_str, sizeof(available_str));

        format_size("GiB", ram->swap_total * 1024ULL, swap_total_str, sizeof(swap_total_str));

        auto left_panel = ftxui::vbox({
            ftxui::text("Total"),
            ftxui::text("Free"),
            ftxui::text("Used"),
            ftxui::text("Available"),
            ftxui::text("Swap Total"),
        });
        
        auto right_panel = ftxui::vbox({
            ftxui::text(total_str),
            ftxui::text(free_str),
            ftxui::text(used_str),
            ftxui::text(available_str),
            ftxui::text(swap_total_str)
        }) | ftxui::center;

        free_ram(ram);

        return make_panel(left_panel, right_panel);
    });

    return make_window(context, "RAM");
}

static
ftxui::Component mainboard_panel(void)
{
    auto context = ftxui::Renderer([] {
        MAINBOARD *mainboard = mainboard_get_info();
        if (mainboard == nullptr) {
            return warning("Mainboard information unavailable");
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

    return make_window(context, "MAINBOARD");
}

static
ftxui::Component battery_panel(void)
{
    auto context = ftxui::Renderer([] {
        BATTERY *battery = battery_get_info();
        if (battery == nullptr) {
            return warning("Battery information unavailable");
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

    return make_window(context, "BATTERY");
}

static
std::string gpu_name(const GPU* gpu)
{
    if (gpu->model) {
        return gpu->model;
    }

    const std::string vendor = gpu->vendor ? gpu->vendor : "";
    if (vendor == PCI_VENDOR_INTEL) {
        return "Intel GPU";
    }

    if (vendor == PCI_VENDOR_AMD) {
        return "AMD GPU";
    }

    return "Unknown GPU";
}

static
std::string gpu_short_name(std::string name)
{
    for (const std::string word : {"NVIDIA ", "GeForce "}) {
        if (const auto pos = name.find(word); pos != std::string::npos) {
            name.erase(pos, word.size());
        }
    }

    return name;
}

static
ftxui::Element gpu_card(const GPUSnapshot &gpu)
{
    ftxui::Elements rows;
    ftxui::Elements values;


    rows.push_back(ftxui::hbox({
        ftxui::text(gpu_short_name(gpu.name)) | ftxui::bold,
        ftxui::filler(),
        ftxui::text(gpu.driver) | ftxui::color(ftxui::Color::GrayLight),
    }));

    if (gpu.stats.load_pct >= 0) {
        rows.push_back(ftxui::hbox({
            ftxui::text("Load "),
            ftxui::gauge(gpu.stats.load_pct / 100.0f) | ftxui::flex | ftxui::color(ACCENT),
            ftxui::text(std::format(" {:3}%", gpu.stats.load_pct)),
        }));
    }

    if (gpu.stats.temp_c >= 0) {
        values.push_back(ftxui::text(std::format("{} °C", gpu.stats.temp_c)));
    }

    if (gpu.stats.power_w >= 0) {
        values.push_back(ftxui::text(std::format("{:.1f} W", gpu.stats.power_w)));
    }

    if (gpu.stats.clock_mhz >= 0) {
        values.push_back(ftxui::text(std::format("{} MHz", gpu.stats.clock_mhz)));
    }

    if (values.empty()) {
        rows.push_back(ftxui::text("No live metrics") | ftxui::dim);
    } else {
        ftxui::Elements line;
        for (auto &value : values) {
            if (!line.empty()) {
                line.push_back(ftxui::filler());
            }
            line.push_back(value);
        }
        rows.push_back(ftxui::hbox(line));
    }

    return ftxui::vbox(rows);
}

static
ftxui::Component gpu_panel(const GPUSampler &sampler)
{
    auto context = ftxui::Renderer([&sampler] {
        ftxui::Elements cards;

        for (const auto &gpu : sampler.latest()) {
            if (!cards.empty()) {
                cards.push_back(ftxui::separator());
            }
            cards.push_back(gpu_card(gpu));
        }

        return ftxui::vbox(cards);
    });

    return make_window(context, "GPU");
}

static
std::string format_rate(double rate)
{
    if (rate < 0.0) {
        return "--";
    }

    const char *unit = "B";
    if (rate >= 1024.0 * 1024.0) {
        unit = "MiB";
    } else if (rate >= 1024.0) {
        unit = "KiB";
    }

    char buffer[32];
    format_size(unit, static_cast<uint64_t>(rate), buffer, sizeof(buffer));

    return std::string(buffer) + "/s";
}

static
ftxui::Element network_card(const NetworkSnapshot &net)
{
    ftxui::Elements rows;

    rows.push_back(ftxui::hbox({
        ftxui::text(net.name) | ftxui::bold,
        ftxui::filler(),
        ftxui::text(net.driver) | ftxui::color(ftxui::Color::GrayLight),
    }));

    rows.push_back(ftxui::hbox({
        net.is_up
            ? ftxui::text("● up")   | ftxui::color(ftxui::Color::Green)
            : ftxui::text("● down") | ftxui::color(ftxui::Color::GrayLight),
        ftxui::text(net.is_wireless ? "  Wi-Fi" : ""),
        ftxui::filler(),
        ftxui::text(net.ipv4),
    }));

    if (net.is_up) {
        rows.push_back(ftxui::hbox({
            ftxui::text("↓ " + format_rate(net.rx_rate)),
            ftxui::filler(),
            ftxui::text("↑ " + format_rate(net.tx_rate)),
        }));
    }

    return ftxui::vbox(rows);
}

static
ftxui::Component network_panel(const NetworkSampler &sampler)
{
    auto context = ftxui::Renderer([&sampler] {
        ftxui::Elements cards;

        for (const auto &net : sampler.latest()) {
            if (!cards.empty()) {
                cards.push_back(ftxui::separator());
            }
            cards.push_back(network_card(net));
        }

        if (cards.empty()) {
            return ftxui::text("No network interfaces") | ftxui::dim;
        }

        return ftxui::vbox(cards);
    });

    return make_window(context, "NETWORK");
}

static
ftxui::Component os_panel(void)
{
    auto context = ftxui::Renderer([] {
        OS *os = os_get_info();
        if (os == nullptr) {
            return warning("OS information unavailable.");
        }

        auto left_panel = ftxui::vbox({
            ftxui::text("Name"),
            ftxui::text("Version ID"),
            ftxui::text("Build ID"),
            ftxui::text("Release Type"),
            ftxui::text("ID"),
            ftxui::text("DE Version"),
            ftxui::text("DE ID")
        });

        auto right_panel = ftxui::vbox({
            ftxui::text(STR_OR_UNK(os->name)),
            ftxui::text(STR_OR_UNK(os->version_id)),
            ftxui::text(STR_OR_UNK(os->build_id)),
            ftxui::text(STR_OR_UNK(os->release_type)),
            ftxui::text(STR_OR_UNK(os->id)),
            ftxui::text(STR_OR_UNK(os->de)),
            ftxui::text(STR_OR_UNK(os->de_id))
        });

        free_os(os);

        return make_panel(left_panel, right_panel);
    });

    return make_window(context, "OPERATING SYSTEM");
}

ftxui::Component get_dashboard(const CPUSampler &cpu_sampler, const GPUSampler &gpu_sampler,
                               const NetworkSampler &network_sampler)
{
    auto left_column = ftxui::Container::Vertical({
        cpu_panel(),
        cpu_usage_panel(cpu_sampler),
        mainboard_panel(),
        os_panel()
    });

    auto right_column = ftxui::Container::Vertical({
        ram_panel(),
        battery_panel(),
        gpu_panel(gpu_sampler),
        network_panel(network_sampler)
    });

    return ftxui::Container::Horizontal({
        left_column | ftxui::size(ftxui::WIDTH, ftxui::EQUAL, 60),
        gap,
        right_column | ftxui::size(ftxui::WIDTH, ftxui::EQUAL, 35),
    }) | ftxui::center;
}

