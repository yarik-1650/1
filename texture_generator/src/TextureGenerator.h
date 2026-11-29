#ifndef TEXTURE_GENERATOR_H
#define TEXTURE_GENERATOR_H

#include <SFML/Graphics.hpp>
#include <string>
#include <functional>
#include <vector>
#include "PerlinNoise.h"

// Типы текстур
enum class TextureType {
    PerlinNoise,
    Checkerboard,
    Gradient,
    Waves,
    Marble,
    Wood,
    Voronoi,
    Turbulence,
    COUNT
};

// Параметры генерации
struct TextureParams {
    int width = 512;
    int height = 512;
    double scale = 8.0;
    int octaves = 6;
    double persistence = 0.5;
    unsigned int seed = 42;
    sf::Color color1 = sf::Color::White;
    sf::Color color2 = sf::Color::Black;
};

class TextureGenerator {
public:
    TextureGenerator();
    
    // Генерация текстуры по типу
    sf::Image generate(TextureType type, const TextureParams& params);
    
    // Получение имени типа текстуры
    static std::string getTypeName(TextureType type);
    
    // Сохранение текстуры в файл
    static bool saveToFile(const sf::Image& image, const std::string& filename);

private:
    PerlinNoise perlin;
    
    // Генераторы отдельных текстур
    sf::Image generatePerlinNoise(const TextureParams& params);
    sf::Image generateCheckerboard(const TextureParams& params);
    sf::Image generateGradient(const TextureParams& params);
    sf::Image generateWaves(const TextureParams& params);
    sf::Image generateMarble(const TextureParams& params);
    sf::Image generateWood(const TextureParams& params);
    sf::Image generateVoronoi(const TextureParams& params);
    sf::Image generateTurbulence(const TextureParams& params);
    
    // Утилиты
    sf::Color blendColors(const sf::Color& c1, const sf::Color& c2, double t);
    sf::Color valueToColor(double value, const sf::Color& c1, const sf::Color& c2);
};

#endif // TEXTURE_GENERATOR_H
