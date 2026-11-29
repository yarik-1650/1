#include "TextureGenerator.h"
#include <cmath>
#include <algorithm>
#include <random>

TextureGenerator::TextureGenerator() {
    perlin.setSeed(42);
}

std::string TextureGenerator::getTypeName(TextureType type) {
    switch (type) {
        case TextureType::PerlinNoise:  return "Perlin Noise";
        case TextureType::Checkerboard: return "Checkerboard";
        case TextureType::Gradient:     return "Gradient";
        case TextureType::Waves:        return "Waves";
        case TextureType::Marble:       return "Marble";
        case TextureType::Wood:         return "Wood";
        case TextureType::Voronoi:      return "Voronoi";
        case TextureType::Turbulence:   return "Turbulence";
        default: return "Unknown";
    }
}

sf::Color TextureGenerator::blendColors(const sf::Color& c1, const sf::Color& c2, double t) {
    t = std::clamp(t, 0.0, 1.0);
    sf::Color result;
    result.r = static_cast<sf::Uint8>(c1.r + t * (c2.r - c1.r));
    result.g = static_cast<sf::Uint8>(c1.g + t * (c2.g - c1.g));
    result.b = static_cast<sf::Uint8>(c1.b + t * (c2.b - c1.b));
    result.a = 255;
    return result;
}

sf::Color TextureGenerator::valueToColor(double value, const sf::Color& c1, const sf::Color& c2) {
    return blendColors(c1, c2, value);
}

sf::Image TextureGenerator::generate(TextureType type, const TextureParams& params) {
    perlin.setSeed(params.seed);
    
    switch (type) {
        case TextureType::PerlinNoise:  return generatePerlinNoise(params);
        case TextureType::Checkerboard: return generateCheckerboard(params);
        case TextureType::Gradient:     return generateGradient(params);
        case TextureType::Waves:        return generateWaves(params);
        case TextureType::Marble:       return generateMarble(params);
        case TextureType::Wood:         return generateWood(params);
        case TextureType::Voronoi:      return generateVoronoi(params);
        case TextureType::Turbulence:   return generateTurbulence(params);
        default:                        return generatePerlinNoise(params);
    }
}

sf::Image TextureGenerator::generatePerlinNoise(const TextureParams& params) {
    sf::Image image;
    image.create(params.width, params.height);
    
    for (int y = 0; y < params.height; y++) {
        for (int x = 0; x < params.width; x++) {
            double nx = static_cast<double>(x) / params.width * params.scale;
            double ny = static_cast<double>(y) / params.height * params.scale;
            
            double value = perlin.octavedNoise(nx, ny, params.octaves, params.persistence);
            
            image.setPixel(x, y, valueToColor(value, params.color1, params.color2));
        }
    }
    
    return image;
}

sf::Image TextureGenerator::generateCheckerboard(const TextureParams& params) {
    sf::Image image;
    image.create(params.width, params.height);
    
    int cells = static_cast<int>(params.scale);
    if (cells < 1) cells = 1;
    
    int cellW = params.width / cells;
    int cellH = params.height / cells;
    
    for (int y = 0; y < params.height; y++) {
        for (int x = 0; x < params.width; x++) {
            int cx = x / cellW;
            int cy = y / cellH;
            bool even = ((cx + cy) % 2) == 0;
            
            image.setPixel(x, y, even ? params.color1 : params.color2);
        }
    }
    
    return image;
}

sf::Image TextureGenerator::generateGradient(const TextureParams& params) {
    sf::Image image;
    image.create(params.width, params.height);
    
    for (int y = 0; y < params.height; y++) {
        for (int x = 0; x < params.width; x++) {
            double t = static_cast<double>(x + y) / (params.width + params.height);
            // Радиальный градиент
            double cx = params.width / 2.0;
            double cy = params.height / 2.0;
            double dx = x - cx;
            double dy = y - cy;
            double dist = std::sqrt(dx * dx + dy * dy);
            double maxDist = std::sqrt(cx * cx + cy * cy);
            double radial = dist / maxDist;
            
            image.setPixel(x, y, valueToColor(radial, params.color1, params.color2));
        }
    }
    
    return image;
}

sf::Image TextureGenerator::generateWaves(const TextureParams& params) {
    sf::Image image;
    image.create(params.width, params.height);
    
    double freq = params.scale * 0.5;
    
    for (int y = 0; y < params.height; y++) {
        for (int x = 0; x < params.width; x++) {
            double nx = static_cast<double>(x) / params.width;
            double ny = static_cast<double>(y) / params.height;
            
            double wave1 = std::sin(nx * freq * 3.14159 * 2.0);
            double wave2 = std::sin(ny * freq * 3.14159 * 2.0);
            double wave3 = std::sin((nx + ny) * freq * 3.14159 * 1.5);
            
            double value = (wave1 + wave2 + wave3) / 3.0;
            value = (value + 1.0) / 2.0; // нормализация в [0, 1]
            
            image.setPixel(x, y, valueToColor(value, params.color1, params.color2));
        }
    }
    
    return image;
}

sf::Image TextureGenerator::generateMarble(const TextureParams& params) {
    sf::Image image;
    image.create(params.width, params.height);
    
    double freq = params.scale;
    
    for (int y = 0; y < params.height; y++) {
        for (int x = 0; x < params.width; x++) {
            double nx = static_cast<double>(x) / params.width * freq;
            double ny = static_cast<double>(y) / params.height * freq;
            
            double turbulence = perlin.octavedNoise(nx, ny, params.octaves, params.persistence);
            double marble = std::sin(nx * 4.0 + turbulence * 10.0);
            double value = (marble + 1.0) / 2.0;
            
            image.setPixel(x, y, valueToColor(value, params.color1, params.color2));
        }
    }
    
    return image;
}

sf::Image TextureGenerator::generateWood(const TextureParams& params) {
    sf::Image image;
    image.create(params.width, params.height);
    
    double freq = params.scale;
    
    for (int y = 0; y < params.height; y++) {
        for (int x = 0; x < params.width; x++) {
            double nx = static_cast<double>(x) / params.width * freq;
            double ny = static_cast<double>(y) / params.height * freq;
            
            double dist = std::sqrt(nx * nx + ny * ny);
            double noise_val = perlin.octavedNoise(nx * 2.0, ny * 2.0, 4, 0.5);
            double ring = std::sin((dist + noise_val * 0.5) * 20.0);
            double value = (ring + 1.0) / 2.0;
            
            // Деревянные цвета
            sf::Color lightWood(210, 160, 100);
            sf::Color darkWood(100, 60, 20);
            image.setPixel(x, y, valueToColor(value, lightWood, darkWood));
        }
    }
    
    return image;
}

sf::Image TextureGenerator::generateVoronoi(const TextureParams& params) {
    sf::Image image;
    image.create(params.width, params.height);
    
    int numPoints = static_cast<int>(params.scale * params.scale);
    if (numPoints < 4) numPoints = 4;
    if (numPoints > 500) numPoints = 500;
    
    // Генерация случайных точек
    std::vector<std::pair<double, double>> points(numPoints);
    std::mt19937 rng(params.seed);
    std::uniform_real_distribution<double> dist(0.0, 1.0);
    
    for (int i = 0; i < numPoints; i++) {
        points[i] = {dist(rng), dist(rng)};
    }
    
    for (int y = 0; y < params.height; y++) {
        for (int x = 0; x < params.width; x++) {
            double px = static_cast<double>(x) / params.width;
            double py = static_cast<double>(y) / params.height;
            
            // Поиск ближайшей и второй ближайшей точки
            double minDist = 1e10;
            double secondMinDist = 1e10;
            
            for (const auto& point : points) {
                double dx = px - point.first;
                double dy = py - point.second;
                double d = std::sqrt(dx * dx + dy * dy);
                
                if (d < minDist) {
                    secondMinDist = minDist;
                    minDist = d;
                } else if (d < secondMinDist) {
                    secondMinDist = d;
                }
            }
            
            // Значение на основе расстояния до границы
            double edge = secondMinDist - minDist;
            double value = std::clamp(edge * 5.0, 0.0, 1.0);
            
            image.setPixel(x, y, valueToColor(value, params.color1, params.color2));
        }
    }
    
    return image;
}

sf::Image TextureGenerator::generateTurbulence(const TextureParams& params) {
    sf::Image image;
    image.create(params.width, params.height);
    
    for (int y = 0; y < params.height; y++) {
        for (int x = 0; x < params.width; x++) {
            double nx = static_cast<double>(x) / params.width * params.scale;
            double ny = static_cast<double>(y) / params.height * params.scale;
            
            // Турбулентность — сумма абсолютных значений шума на разных частотах
            double value = 0.0;
            double frequency = 1.0;
            double amplitude = 1.0;
            
            for (int i = 0; i < params.octaves; i++) {
                value += std::abs(perlin.noise(nx * frequency, ny * frequency) * 2.0 - 1.0) * amplitude;
                amplitude *= params.persistence;
                frequency *= 2.0;
            }
            
            value = std::clamp(value, 0.0, 1.0);
            image.setPixel(x, y, valueToColor(value, params.color1, params.color2));
        }
    }
    
    return image;
}

bool TextureGenerator::saveToFile(const sf::Image& image, const std::string& filename) {
    return image.saveToFile(filename);
}
