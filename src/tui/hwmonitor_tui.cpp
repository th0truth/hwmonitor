#include <cstdlib>

#include "tui/dashboard.hpp"

int main(void)
{
    auto dashboard = get_dashboard();
    
    auto screen = ftxui::App::Fullscreen();
    screen.Loop(dashboard);

    return EXIT_SUCCESS;
}