#pragma once

#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp> 

inline const auto ACCENT = ftxui::Color::Cyan;

inline const auto gap = ftxui::Renderer([] {return ftxui::text(" "); });