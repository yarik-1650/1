#ifndef UI_H
#define UI_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <functional>

// Простой элемент UI - кнопка
struct UIButton {
    sf::RectangleShape shape;
    sf::Text text;
    bool hovered = false;
    bool pressed = false;
    std::function<void()> onClick;
};

// Ползунок
struct UISlider {
    sf::RectangleShape track;
    sf::RectangleShape fill;
    sf::CircleShape handle;
    sf::Text label;
    sf::Text valueText;
    float minValue = 0.0f;
    float maxValue = 1.0f;
    float currentValue = 0.5f;
    bool dragging = false;
    std::function<void(float)> onChange;
};

class UI {
public:
    UI(sf::RenderWindow& window);
    
    // Добавление кнопки
    void addButton(const std::string& label, float x, float y, 
                   float width, float height, std::function<void()> callback);
    
    // Добавление ползунка
    void addSlider(const std::string& label, float x, float y,
                   float width, float minValue, float maxValue,
                   float defaultValue, std::function<void(float)> callback);
    
    // Обработка событий
    void handleEvent(const sf::Event& event);
    
    // Отрисовка
    void draw();
    
    // Обновление позиции ползунков
    void updateSliderValue(int index, float value);
    
    // Получение количества элементов
    int getSliderCount() const { return sliders.size(); }
    int getButtonCount() const { return buttons.size(); }

private:
    sf::RenderWindow& window;
    sf::Font font;
    std::vector<UIButton> buttons;
    std::vector<UISlider> sliders;
    
    bool fontLoaded = false;
    
    // Цвета
    sf::Color buttonColor = sf::Color(60, 60, 80);
    sf::Color buttonHoverColor = sf::Color(80, 80, 120);
    sf::Color buttonPressedColor = sf::Color(100, 100, 160);
    sf::Color sliderTrackColor = sf::Color(40, 40, 50);
    sf::Color sliderFillColor = sf::Color(100, 150, 255);
    sf::Color sliderHandleColor = sf::Color(200, 220, 255);
    sf::Color textColor = sf::Color(220, 220, 240);
    
    void initFont();
};

#endif // UI_H
