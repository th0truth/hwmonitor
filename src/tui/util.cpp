#include "tui/base.hpp"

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
                state.inner | ftxui::borderStyled(ftxui::ROUNDED, ACCENT),
                ftxui::vbox({
                    ftxui::hbox({
                        ftxui::emptyElement() | ftxui::size(ftxui::WIDTH, ftxui::EQUAL, 1),
                        ftxui::text(state.title) | ftxui::bold | ftxui::color(ACCENT)
                    }),
                }),
            }) | ftxui::clear_under;
        }
    });
}

ftxui::Element make_panel(
    ftxui::Element left_panel, ftxui::Element right_panel
)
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
