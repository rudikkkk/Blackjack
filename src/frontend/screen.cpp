#include <frontend/screen.hpp>
#include <frontend/app.hpp>
#include <frontend/card_renderer.hpp>
#include <frontend/player_panel.hpp>
#include <string>

front::Label& Screen::label(front::Group& parent, std::string text,
                            int x, int y, int w, int h, int font) {
    auto& item = parent.create<front::Label>(std::move(text), front::Size{w, h});
    const auto origin = parent.position();
    item.set_position({origin.x + x, origin.y + y});
    item.set_size({w, h});
    item.set_font_size(font);
    return item;
}

front::Button& Screen::button(front::Group& parent, std::string text,
                              int x, int y, int w, int h,
                              std::function<void()> callback) {
    auto& item = parent.create<front::Button>(std::move(text), front::Size{w, h});
    const auto origin = parent.position();
    item.set_position({origin.x + x, origin.y + y});
    item.set_size({w, h});
    item.set_on_click([this, callback = std::move(callback)]() mutable {
        // Не уничтожаем экран прямо внутри FLTK callback.
        app_.post(std::move(callback));
    });
    return item;
}

front::Group& Screen::panel(front::Group& parent, int x, int y, int w, int h) {
    auto& item = parent.create<front::Group>(front::Size{w, h});
    const auto origin = parent.position();
    item.set_position({origin.x + x, origin.y + y});
    item.set_size({w, h});
    return item;
}

void Screen::menu_button(front::Group& root) {
    button(root, "В меню", 20, 20, 140, 42, [this] { app_.show_menu(); });
}

void Screen::table(front::Group& root, const backend::GameData& data, int dy) {
    auto& dealer = panel(root, centered_x(500), dy + 58, 500, 130);
    dealer.set_background({246, 248, 242});
    label(dealer, "ДИЛЕР", 15, 6, 470, 24, 17);
    CardRenderer::render(dealer, data.dealer_.hand_, centered_x(470), dy + 91, 470, 48, 67, app_.sample_cards());
    const bool dealer_revealed = data.state_ == backend::States::End;
    label(dealer,
          dealer_revealed ? "Очки дилера: " + std::to_string(data.dealer_.hand_.total_)
                          : "Очки дилера скрыты до завершения ходов",
          15, 102, 470, 22, 13);

    const int panel_w = 590;
    const int panel_h = 190;
    const int left = centered_x(2 * panel_w + 44);
    const int right = left + panel_w + 44;
    const int top = dy + 195;
    const int bottom = dy + 410;
    for (std::size_t i = 0; i < data.players_.size(); ++i) {
        int x = (i % 2 == 0) ? left : right;
        int y = (i < 2) ? top : bottom;
        if (data.players_.size() == 1) {
            x = centered_x(panel_w); y = dy + 300;
        } else if (data.players_.size() == 2) {
            x = i == 0 ? left : right; y = dy + 300;
        } else if (data.players_.size() == 3 && i == 2) {
            x = centered_x(panel_w); y = bottom;
        }
        const bool active = i == data.current_player_ &&
            (data.state_ == backend::States::Betting ||
             data.state_ == backend::States::PlayersTurns);
        PlayerPanel::render(root, data.players_[i], i, active, x, y, panel_w, panel_h,
                            data.state_ == backend::States::End, app_.sample_cards());
    }
}
