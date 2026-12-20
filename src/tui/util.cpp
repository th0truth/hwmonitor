#include "tui/base.hpp"

ftxui::Component make_window(ftxui::Component inner, std::string title)
{
    return ftxui::Renderer(inner, [inner, title] {
        return ftxui::dbox({
            inner->Render() | ftxui::borderStyled(ftxui::ROUNDED, ACCENT),
            ftxui::vbox({
                ftxui::hbox({
                    ftxui::emptyElement() | ftxui::size(ftxui::WIDTH, ftxui::EQUAL, 1),
                    ftxui::text(title) | ftxui::bold | ftxui::color(ACCENT)
                }),
            }),
        });
    });
}

ftxui::Element make_panel(ftxui::Element left_panel, ftxui::Element right_panel)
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

ftxui::Element warning(std::string text)
{
    return ftxui::text(text)
            | ftxui::color(ftxui::Color::Red)
            | ftxui::center;
}
