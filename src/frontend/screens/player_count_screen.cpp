#include <frontend/screens/player_count_screen.hpp>
#include <frontend/app.hpp>
#include <string>
void PlayerCountScreen::render(front::Group& root) {
    const int top = centered_y(280);
    label(root, "ВЫБОР ИГРОКОВ", centered_x(500), top, 500, 60, 32).set_text_color(front::colors::blue);
    label(root, "Сколько игроков будет за столом?", centered_x(500), top + 95, 500, 45, 21);
    for (std::size_t count = 1; count <= 4; ++count) {
        const int x = centered_x(4 * 135 + 3 * 50) + static_cast<int>(count - 1) * 185;
        button(root, std::to_string(count), x, top + 190, 135, 90,
               [this, count] { app_.start_game(count); });
    }
    menu_button(root);
}
