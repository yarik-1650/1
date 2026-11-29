#include "UI.h"
#include <iostream>
#include <sstream>
#include <iomanip>

UI::UI(sf::RenderWindow& window) : window(window) {
    initFont();
}

void UI::initFont() {
    // Пробуем загрузить стандартные шрифты
    std::vector<std::string> fontPaths = {
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "/System/Library/Fonts/Helvetica.ttc",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/freefont/FreeSans.ttf",
        "resources/DejaVuSans.ttf"
    };
    
    for (const auto& path : fontPaths) {
        if (font.loadFromFile(path)) {
            fontLoaded = true;
            break;
        }
    }
    
    if (!fontLoaded) {
        std::cerr << "Warning: Could not load any font. UI text may not display." << std::endl;
    }
}

void UI::addButton(const std::string& label, float x, float y,
                   float width, float height, std::function<void()> callback) {
    UIButton btn;
    btn.shape.setSize(sf::Vector2f(width, height));
    btn.shape.setPosition(x, y);
    btn.shape.setFillColor(buttonColor);
    btn.shape.setOutlineColor(sf::Color(100, 100, 140));
    btn.shape.setOutlineThickness(1.0f);
    
    btn.text.setFont(font);
    btn.text.setString(label);
    btn.text.setCharacterSize(14);
    btn.text.setFillColor(textColor);
    
    // Центрирование текста
    sf::FloatRect textBounds = btn.text.getLocalBounds();
    btn.text.setPosition(
        x + (width - textBounds.width) / 2 - textBounds.left,
        y + (height - textBounds.height) / 2 - textBounds.top
    );
    
    btn.onClick = callback;
    buttons.push_back(btn);
}

void UI::addSlider(const std::string& label, float x, float y,
                   float width, float minValue, float maxValue,
                   float defaultValue, std::function<void(float)> callback) {
    UISlider slider;
    
    // Track
    slider.track.setSize(sf::Vector2f(width, 6));
    slider.track.setPosition(x, y + 20);
    slider.track.setFillColor(sliderTrackColor);
    
    // Fill
    float ratio = (defaultValue - minValue) / (maxValue - minValue);
    slider.fill.setSize(sf::Vector2f(width * ratio, 6));
    slider.fill.setPosition(x, y + 20);
    slider.fill.setFillColor(sliderFillColor);
    
    // Handle
    slider.handle.setRadius(8);
    slider.handle.setFillColor(sliderHandleColor);
    slider.handle.setOutlineColor(sf::Color(255, 255, 255, 150));
    slider.handle.setOutlineThickness(2);
    slider.handle.setPosition(x + width * ratio - 8, y + 15);
    
    // Label
    slider.label.setFont(font);
    slider.label.setString(label);
    slider.label.setCharacterSize(12);
    slider.label.setFillColor(textColor);
    slider.label.setPosition(x, y);
    
    // Value text
    slider.valueText.setFont(font);
    slider.valueText.setCharacterSize(12);
    slider.valueText.setFillColor(sf::Color(150, 200, 255));
    
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1) << defaultValue;
    slider.valueText.setString(oss.str());
    slider.valueText.setPosition(x + width + 10, y);
    
    slider.minValue = minValue;
    slider.maxValue = maxValue;
    slider.currentValue = defaultValue;
    slider.onChange = callback;
    
    sliders.push_back(slider);
}

void UI::handleEvent(const sf::Event& event) {
    sf::Vector2f mousePos(static_cast<float>(sf::Mouse::getPosition(window).x),
                           static_cast<float>(sf::Mouse::getPosition(window).y));
    
    if (event.type == sf::Event::MouseButtonPressed) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            // Проверка кнопок
            for (auto& btn : buttons) {
                if (btn.shape.getGlobalBounds().contains(mousePos)) {
                    btn.pressed = true;
                    btn.shape.setFillColor(buttonPressedColor);
                    if (btn.onClick) btn.onClick();
                }
            }
            
            // Проверка ползунков
            for (auto& slider : sliders) {
                sf::FloatRect handleBounds = slider.handle.getGlobalBounds();
                // Увеличенная область для клика
                sf::FloatRect clickArea(
                    slider.track.getPosition().x,
                    slider.track.getPosition().y - 10,
                    slider.track.getSize().x,
                    slider.track.getSize().y + 20
                );
                if (clickArea.contains(mousePos)) {
                    slider.dragging = true;
                }
            }
        }
    }
    
    if (event.type == sf::Event::MouseButtonReleased) {
        if (event.mouseButton.button == sf::Mouse::Left) {
            for (auto& btn : buttons) {
                btn.pressed = false;
                btn.shape.setFillColor(buttonColor);
            }
            for (auto& slider : sliders) {
                slider.dragging = false;
            }
        }
    }
    
    if (event.type == sf::Event::MouseMoved) {
        // Hover для кнопок
        for (auto& btn : buttons) {
            btn.hovered = btn.shape.getGlobalBounds().contains(mousePos);
            if (!btn.pressed) {
                btn.shape.setFillColor(btn.hovered ? buttonHoverColor : buttonColor);
            }
        }
        
        // Dragging ползунков
        for (auto& slider : sliders) {
            if (slider.dragging) {
                float trackX = slider.track.getPosition().x;
                float trackWidth = slider.track.getSize().x;
                float ratio = (mousePos.x - trackX) / trackWidth;
                ratio = std::clamp(ratio, 0.0f, 1.0f);
                
                slider.currentValue = slider.minValue + ratio * (slider.maxValue - slider.minValue);
                
                // Обновление визуала
                slider.fill.setSize(sf::Vector2f(trackWidth * ratio, 6));
                slider.handle.setPosition(trackX + trackWidth * ratio - 8, slider.track.getPosition().y - 5);
                
                // Обновление текста
                std::ostringstream oss;
                oss << std::fixed << std::setprecision(1) << slider.currentValue;
                slider.valueText.setString(oss.str());
                
                if (slider.onChange) slider.onChange(slider.currentValue);
            }
        }
    }
}

void UI::draw() {
    // Рисуем кнопки
    for (const auto& btn : buttons) {
        window.draw(btn.shape);
        window.draw(btn.text);
    }
    
    // Рисуем ползунки
    for (const auto& slider : sliders) {
        window.draw(slider.track);
        window.draw(slider.fill);
        window.draw(slider.handle);
        window.draw(slider.label);
        window.draw(slider.valueText);
    }
}

void UI::updateSliderValue(int index, float value) {
    if (index >= 0 && index < static_cast<int>(sliders.size())) {
        auto& slider = sliders[index];
        slider.currentValue = value;
        float ratio = (value - slider.minValue) / (slider.maxValue - slider.minValue);
        float trackX = slider.track.getPosition().x;
        float trackWidth = slider.track.getSize().x;
        
        slider.fill.setSize(sf::Vector2f(trackWidth * ratio, 6));
        slider.handle.setPosition(trackX + trackWidth * ratio - 8, slider.track.getPosition().y - 5);
        
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(1) << value;
        slider.valueText.setString(oss.str());
    }
}
