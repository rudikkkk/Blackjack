#pragma once
#include <backend/GameData.hpp>
#include <front/front.hpp>
#include <functional>
#include <memory>
#include <string>

class App;

inline constexpr int WINDOW_WIDTH = 1280;
inline constexpr int WINDOW_HEIGHT = 900;

// Координата, при которой элемент данного размера стоит по центру окна.
constexpr int centered_x(int width) { return (WINDOW_WIDTH - width) / 2; }
constexpr int centered_y(int height) { return (WINDOW_HEIGHT - height) / 2; }

class Screen {
public:
    explicit Screen(App& app) : app_(app) {}
    virtual ~Screen() = default;
    virtual void render(front::Group& root) = 0;
protected:
    App& app_;
    front::Label& label(front::Group& parent, std::string text,
                        int x, int y, int w, int h, int font = 18);
    front::Button& button(front::Group& parent, std::string text,
                          int x, int y, int w, int h,
                          std::function<void()> callback);
    front::Group& panel(front::Group& parent, int x, int y, int w, int h);
    // Кнопка выхода в меню в левом верхнем углу.
    void menu_button(front::Group& root);
    // Стол: дилер и панели игроков с картами.
    void table(front::Group& root, const backend::GameData& data, int dy);
};
