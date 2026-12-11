#include <frontend/screens/game_screen.hpp>
#include <frontend/app.hpp>
#include <string>

void GameScreen::render(front::Group& root) {
    const auto& data = app_.game_data();
    // Сдвиг, центрирующий стол по вертикали (от y=12 до низа строки ошибки, y=805).
    const int dy = centered_y(805 - 12) - 12;
    label(root, "BLACKJACK TABLE", centered_x(400), dy + 12, 400, 38, 25).set_text_color(front::colors::blue);

    menu_button(root);
    table(root, data, dy);

    if (data.state_ == backend::States::Betting && data.current_player_ < data.players_.size()) {
        const auto& player = data.players_[data.current_player_];
        label(root, "Игрок " + std::to_string(data.current_player_ + 1) +
                    " — укажите ставку", centered_x(760), dy + 650, 760, 30, 19);
        label(root, "Доступно: " + std::to_string(player.balance_) +
                    "     Минимум: " + std::to_string(backend::MIN_BET),
              centered_x(600), dy + 683, 600, 25, 15);
        auto& amount = root.create<front::NumberInput>(front::Size{150, 42});
        amount.set_position({centered_x(400), dy + 718});
        amount.set_size({150, 42});
        amount.set_value(std::to_string(app_.selected_bet()));
        button(root, "Подтвердить ставку", centered_x(400) + 170, dy + 718, 230, 44, [this, &amount] {
            try { app_.place_bet(std::stoi(amount.value())); }
            catch (...) { app_.place_bet(0); }
        });
    } else if (data.state_ == backend::States::PlayersTurns) {
        label(root, "Ход игрока " + std::to_string(data.current_player_ + 1),
              centered_x(560), dy + 675, 560, 30, 19);
        button(root, "Взять карту", centered_x(470), dy + 720, 210, 52, [this] { app_.hit(); });
        button(root, "Остановиться", centered_x(470) + 240, dy + 720, 230, 52, [this] { app_.stand(); });
    } else if (data.state_ == backend::States::DealerTurn) {
        label(root, "Ход дилера...", centered_x(400), dy + 710, 400, 35, 19);
    }
}
