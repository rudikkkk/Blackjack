#include <frontend/screens/menu_screen.hpp>
#include <frontend/app.hpp>
void MenuScreen::render(front::Group& root) {
    const int top = centered_y(470);
    label(root, "BLACKJACK", centered_x(600), top, 600, 70, 42).set_text_color(front::colors::blue);
    label(root, "Карточная игра против дилера", centered_x(600), top + 90, 600, 40, 22);
    button(root, "Играть", centered_x(320), top + 205, 320, 72, [this] { app_.show_player_count(); });
    button(root, "Правила", centered_x(320), top + 300, 320, 72, [this] { app_.show_rules(); });
    label(root, "От 1 до 4 игроков за одним столом", centered_x(500), top + 435, 500, 35, 17);
}
