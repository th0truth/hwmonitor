#pragma once

#include "tui/base.hpp"

ftxui::Component make_window(
    ftxui::Component inner, std::string title,
    int left, int top, int width, int height
);

ftxui::Element make_panel(
    ftxui::Element left_panel, ftxui::Element right_panel
);

ftxui::Element warning(std::string text);