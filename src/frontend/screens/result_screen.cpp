#include <frontend/screens/result_screen.hpp>
#include <frontend/app.hpp>

void ResultScreen::render(front::Group& root) {
    // Блок от заголовка (y=12) до низа кнопок (y=700) стоит по центру.
    const int dy = centered_y(700 - 12) - 12;
    label(root, "ИТОГИ РАЗДАЧИ", centered_x(440), dy + 12, 440, 38, 25)
        .set_text_color(front::colors::blue);
    table(root, app_.game_data(), dy);
    button(root, "Новая раздача", centered_x(240), dy + 640, 240, 60,
           [this] { app_.next_round(); });
    menu_button(root);
}
