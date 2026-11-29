/**
 * ============================================
 *   Texture Generator - Процедурный генератор текстур
 *   C++ / SFML
 * ============================================
 * 
 * Управление:
 *   [1-8]     - Выбор типа текстуры
 *   [←/→]     - Предыдущая/Следующая текстура
 *   [R]       - Случайный seed
 *   [S]       - Сохранить текстуру в PNG
 *   [Space]   - Перегенерировать с текущими параметрами
 *   [Esc]     - Выход
 * 
 * Интерфейс:
 *   Ползунки справа позволяют настраивать параметры
 *   Кнопки для быстрого выбора типа текстуры
 */

#include <SFML/Graphics.hpp>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <random>
#include "TextureGenerator.h"
#include "UI.h"

int main() {
    // ==========================================
    //  Настройка окна
    // ==========================================
    const int WINDOW_WIDTH = 1100;
    const int WINDOW_HEIGHT = 700;
    const int TEXTURE_SIZE = 512;
    const int PANEL_WIDTH = 320;
    
    sf::RenderWindow window(
        sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT),
        "Texture Generator - Процедурный генератор текстур",
        sf::Style::Titlebar | sf::Style::Close
    );
    
    window.setVerticalSyncEnabled(true);
    
    // ==========================================
    //  Инициализация
    // ==========================================
    TextureGenerator generator;
    
    TextureParams params;
    params.width = TEXTURE_SIZE;
    params.height = TEXTURE_SIZE;
    params.scale = 8.0;
    params.octaves = 6;
    params.persistence = 0.5;
    params.seed = 42;
    
    TextureType currentType = TextureType::PerlinNoise;
    sf::Image currentImage;
    sf::Texture displayTexture;
    sf::Sprite displaySprite;
    
    bool needsRegeneration = true;
    
    // ==========================================
    //  UI Панель
    // ==========================================
    UI ui(window);
    
    // Панель справа
    sf::RectangleShape panel;
    panel.setSize(sf::Vector2f(PANEL_WIDTH, WINDOW_HEIGHT));
    panel.setPosition(WINDOW_WIDTH - PANEL_WIDTH, 0);
    panel.setFillColor(sf::Color(25, 25, 35));
    panel.setOutlineColor(sf::Color(60, 60, 80));
    panel.setOutlineThickness(2);
    
    // Заголовок
    sf::Font font;
    bool fontLoaded = false;
    std::vector<std::string> fontPaths = {
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Regular.ttf",
        "/usr/share/fonts/TTF/DejaVuSans.ttf",
        "/System/Library/Fonts/Helvetica.ttc",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/freefont/FreeSans.ttf"
    };
    for (const auto& path : fontPaths) {
        if (font.loadFromFile(path)) {
            fontLoaded = true;
            break;
        }
    }
    
    // Заголовок приложения
    sf::Text titleText;
    titleText.setFont(font);
    titleText.setString("TEXTURE GENERATOR");
    titleText.setCharacterSize(18);
    titleText.setFillColor(sf::Color(180, 200, 255));
    titleText.setPosition(WINDOW_WIDTH - PANEL_WIDTH + 20, 15);
    
    // Название текущей текстуры
    sf::Text typeNameText;
    typeNameText.setFont(font);
    typeNameText.setCharacterSize(16);
    typeNameText.setFillColor(sf::Color(100, 200, 255));
    typeNameText.setPosition(WINDOW_WIDTH - PANEL_WIDTH + 20, 45);
    
    // Информация о горячих клавишах
    sf::Text helpText;
    helpText.setFont(font);
    helpText.setCharacterSize(11);
    helpText.setFillColor(sf::Color(150, 150, 170));
    helpText.setPosition(WINDOW_WIDTH - PANEL_WIDTH + 20, WINDOW_HEIGHT - 150);
    helpText.setString(
        "Controls:\n"
        "[1-8] Select texture\n"
        "[Left/Right] Prev/Next\n"
        "[R] Random seed\n"
        "[S] Save as PNG\n"
        "[Space] Regenerate\n"
        "[Esc] Exit"
    );
    
    // Статус
    sf::Text statusText;
    statusText.setFont(font);
    statusText.setCharacterSize(12);
    statusText.setFillColor(sf::Color(100, 255, 100));
    statusText.setPosition(WINDOW_WIDTH - PANEL_WIDTH + 20, WINDOW_HEIGHT - 25);
    
    // ==========================================
    //  Кнопки типов текстур
    // ==========================================
    int numTypes = static_cast<int>(TextureType::COUNT);
    float btnWidth = 140;
    float btnHeight = 30;
    float btnStartX = WINDOW_WIDTH - PANEL_WIDTH + 15;
    float btnStartY = 80;
    float btnSpacing = 35;
    
    for (int i = 0; i < numTypes; i++) {
        TextureType type = static_cast<TextureType>(i);
        float bx = btnStartX + (i % 2) * (btnWidth + 5);
        float by = btnStartY + (i / 2) * btnSpacing;
        
        ui.addButton(TextureGenerator::getTypeName(type), bx, by, btnWidth, btnHeight,
            [&, type, i]() {
                currentType = type;
                needsRegeneration = true;
            });
    }
    
    // ==========================================
    //  Ползунки параметров
    // ==========================================
    float sliderStartY = btnStartY + (numTypes / 2 + 1) * btnSpacing + 20;
    float sliderWidth = 200;
    float sliderX = WINDOW_WIDTH - PANEL_WIDTH + 20;
    
    // Scale
    ui.addSlider("Scale", sliderX, sliderStartY, sliderWidth, 1.0f, 32.0f, 8.0f,
        [&](float val) { params.scale = val; needsRegeneration = true; });
    
    // Octaves
    ui.addSlider("Octaves", sliderX, sliderStartY + 55, sliderWidth, 1.0f, 10.0f, 6.0f,
        [&](float val) { params.octaves = static_cast<int>(val); needsRegeneration = true; });
    
    // Persistence
    ui.addSlider("Persistence", sliderX, sliderStartY + 110, sliderWidth, 0.1f, 1.0f, 0.5f,
        [&](float val) { params.persistence = val; needsRegeneration = true; });
    
    // Seed
    ui.addSlider("Seed", sliderX, sliderStartY + 165, sliderWidth, 0.0f, 999.0f, 42.0f,
        [&](float val) { params.seed = static_cast<unsigned int>(val); needsRegeneration = true; });
    
    // ==========================================
    //  Рамка для текстуры
    // ==========================================
    sf::RectangleShape textureFrame;
    textureFrame.setSize(sf::Vector2f(TEXTURE_SIZE + 4, TEXTURE_SIZE + 4));
    textureFrame.setPosition((WINDOW_WIDTH - PANEL_WIDTH - TEXTURE_SIZE) / 2.0f - 2, 
                             (WINDOW_HEIGHT - TEXTURE_SIZE) / 2.0f - 2);
    textureFrame.setFillColor(sf::Color::Transparent);
    textureFrame.setOutlineColor(sf::Color(80, 80, 100));
    textureFrame.setOutlineThickness(2);
    
    // ==========================================
    //  Главный цикл
    // ==========================================
    while (window.isOpen()) {
        // Обработка событий
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            
            // Обработка UI
            ui.handleEvent(event);
            
            // Клавиатурное управление
            if (event.type == sf::Event::KeyPressed) {
                switch (event.key.code) {
                    case sf::Keyboard::Escape:
                        window.close();
                        break;
                    
                    case sf::Keyboard::Num1: case sf::Keyboard::Numpad1:
                        currentType = TextureType::PerlinNoise; needsRegeneration = true; break;
                    case sf::Keyboard::Num2: case sf::Keyboard::Numpad2:
                        currentType = TextureType::Checkerboard; needsRegeneration = true; break;
                    case sf::Keyboard::Num3: case sf::Keyboard::Numpad3:
                        currentType = TextureType::Gradient; needsRegeneration = true; break;
                    case sf::Keyboard::Num4: case sf::Keyboard::Numpad4:
                        currentType = TextureType::Waves; needsRegeneration = true; break;
                    case sf::Keyboard::Num5: case sf::Keyboard::Numpad5:
                        currentType = TextureType::Marble; needsRegeneration = true; break;
                    case sf::Keyboard::Num6: case sf::Keyboard::Numpad6:
                        currentType = TextureType::Wood; needsRegeneration = true; break;
                    case sf::Keyboard::Num7: case sf::Keyboard::Numpad7:
                        currentType = TextureType::Voronoi; needsRegeneration = true; break;
                    case sf::Keyboard::Num8: case sf::Keyboard::Numpad8:
                        currentType = TextureType::Turbulence; needsRegeneration = true; break;
                    
                    case sf::Keyboard::Left:
                        currentType = static_cast<TextureType>(
                            (static_cast<int>(currentType) - 1 + numTypes) % numTypes);
                        needsRegeneration = true;
                        break;
                    
                    case sf::Keyboard::Right:
                        currentType = static_cast<TextureType>(
                            (static_cast<int>(currentType) + 1) % numTypes);
                        needsRegeneration = true;
                        break;
                    
                    case sf::Keyboard::R: {
                        std::random_device rd;
                        params.seed = rd() % 1000;
                        ui.updateSliderValue(3, static_cast<float>(params.seed));
                        needsRegeneration = true;
                        break;
                    }
                    
                    case sf::Keyboard::S: {
                        std::string filename = "texture_" + 
                            TextureGenerator::getTypeName(currentType) + "_" +
                            std::to_string(params.seed) + ".png";
                        // Заменяем пробелы на подчёркивания
                        for (auto& c : filename) if (c == ' ') c = '_';
                        
                        if (TextureGenerator::saveToFile(currentImage, filename)) {
                            statusText.setString("Saved: " + filename);
                            statusText.setFillColor(sf::Color(100, 255, 100));
                        } else {
                            statusText.setString("Error saving file!");
                            statusText.setFillColor(sf::Color(255, 100, 100));
                        }
                        break;
                    }
                    
                    case sf::Keyboard::Space:
                        needsRegeneration = true;
                        break;
                    
                    default:
                        break;
                }
            }
        }
        
        // ==========================================
        //  Генерация текстуры (при необходимости)
        // ==========================================
        if (needsRegeneration) {
            auto start = std::chrono::high_resolution_clock::now();
            
            currentImage = generator.generate(currentType, params);
            displayTexture.loadFromImage(currentImage);
            displaySprite.setTexture(displayTexture, true);
            
            // Центрирование текстуры в левой части окна
            float displayAreaWidth = WINDOW_WIDTH - PANEL_WIDTH;
            float texX = (displayAreaWidth - TEXTURE_SIZE) / 2.0f;
            float texY = (WINDOW_HEIGHT - TEXTURE_SIZE) / 2.0f;
            displaySprite.setPosition(texX, texY);
            
            auto end = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
            
            // Обновление текста
            typeNameText.setString(TextureGenerator::getTypeName(currentType));
            
            std::ostringstream status;
            status << "Generated in " << duration.count() << "ms | Seed: " << params.seed;
            statusText.setString(status.str());
            statusText.setFillColor(sf::Color(100, 255, 100));
            
            needsRegeneration = false;
        }
        
        // ==========================================
        //  Отрисовка
        // ==========================================
        window.clear(sf::Color(15, 15, 25));
        
        // Фон для области текстуры
        sf::RectangleShape textureBg;
        float displayAreaWidth = WINDOW_WIDTH - PANEL_WIDTH;
        textureBg.setSize(sf::Vector2f(displayAreaWidth, WINDOW_HEIGHT));
        textureBg.setPosition(0, 0);
        textureBg.setFillColor(sf::Color(20, 20, 30));
        window.draw(textureBg);
        
        // Текстура
        window.draw(displaySprite);
        window.draw(textureFrame);
        
        // Панель управления
        window.draw(panel);
        window.draw(titleText);
        window.draw(typeNameText);
        window.draw(helpText);
        window.draw(statusText);
        
        // UI элементы
        ui.draw();
        
        // Отображение
        window.display();
    }
    
    return 0;
}
