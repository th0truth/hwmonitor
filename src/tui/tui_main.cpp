#include <ftxui/component/app.hpp>
#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp> 
#include <string>

// int main()
// {
//     auto cpu_context = ftxui::Renderer([&] {
//         return ftxui::vbox({
//             ftxui::text("CPU info"),
//         });
//     });
    
//     auto cpu = ftxui::Window({
//         .inner = cpu_context,
//         .title = "CPU",
//         .left = 0,
//         .top = 0,
//         .width = 50,
//         .height = 30,
//         .resize_left = false,
//         .resize_right = false,
//         .resize_top = false,
//         .resize_down = false
//     });
    
//     auto window_container = ftxui::Container::Stacked({
//         cpu
//     });

//     auto layout = ftxui::Container::Vertical({
//         window_container
//     });

//     auto screen = ftxui::App::Fullscreen();
//     screen.Loop(layout);

//     return EXIT_SUCCESS;
// }
