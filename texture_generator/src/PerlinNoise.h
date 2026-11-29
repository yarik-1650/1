#ifndef PERLIN_NOISE_H
#define PERLIN_NOISE_H

#include <vector>
#include <cmath>

class PerlinNoise {
public:
    PerlinNoise(unsigned int seed = 0);
    
    // Генерация шума в точке (x, y) — возвращает значение [0, 1]
    double noise(double x, double y) const;
    
    // Октавный шум (более детализированный)
    double octavedNoise(double x, double y, int octaves = 6, double persistence = 0.5) const;
    
    // Установка нового сида
    void setSeed(unsigned int seed);

private:
    std::vector<int> p; // Перестановки
    
    void initialize(unsigned int seed);
    double fade(double t) const;
    double lerp(double t, double a, double b) const;
    double grad(int hash, double x, double y) const;
};

#endif // PERLIN_NOISE_H
