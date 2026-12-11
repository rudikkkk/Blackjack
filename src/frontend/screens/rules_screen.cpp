#include <frontend/screens/rules_screen.hpp>
#include <frontend/app.hpp>
void RulesScreen::render(front::Group& root) {
    const int top = centered_y(541);
    label(root, "ПРАВИЛА BLACKJACK", centered_x(600), top, 600, 55, 30).set_text_color(front::colors::blue);
    const char* rules[] = {
        "Цель: набрать больше очков, чем дилер, не превышая 21.",
        "Карты 2–10 дают значение своего номинала.",
        "Валет, дама и король дают 10 очков.",
        "Туз считается за 1 или 11 очков — выбирается выгодное значение.",
        "Blackjack — 21 очко на первых двух картах.",
        "В свой ход можно взять карту (Hit) или остановиться (Stand).",
        "Если сумма очков больше 21, игрок проигрывает.",
        "Дилер открывает закрытую карту и добирает до установленного порога."
    };
    int y = top + 100;
    for (const char* rule : rules) {
        label(root, rule, centered_x(890), y, 890, 42, 17);
        y += 57;
    }
    menu_button(root);
}
