#include "PerlinNoise.h"
#include <algorithm>
#include <numeric>
#include <random>

PerlinNoise::PerlinNoise(unsigned int seed) {
    initialize(seed);
}

void PerlinNoise::initialize(unsigned int seed) {
    p.resize(256);
    std::iota(p.begin(), p.end(), 0);
    
    // Перемешивание с использованием seed
    std::default_random_engine engine(seed);
    std::shuffle(p.begin(), p.end(), engine);
    
    // Дублируем для избежания переполнения
    p.insert(p.end(), p.begin(), p.end());
}

void PerlinNoise::setSeed(unsigned int seed) {
    initialize(seed);
}

double PerlinNoise::fade(double t) const {
    // Функция сглаживания: 6t^5 - 15t^4 + 10t^3
    return t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
}

double PerlinNoise::lerp(double t, double a, double b) const {
    return a + t * (b - a);
}

double PerlinNoise::grad(int hash, double x, double y) const {
    // Преобразование хеша в направление градиента
    int h = hash & 7;
    double u = h < 4 ? x : y;
    double v = h < 4 ? y : x;
    return ((h & 1) ? -u : u) + ((h & 2) ? -v : v);
}

double PerlinNoise::noise(double x, double y) const {
    // Целая часть координат (ячейка)
    int X = static_cast<int>(std::floor(x)) & 255;
    int Y = static_cast<int>(std::floor(y)) & 255;
    
    // Дробная часть
    x -= std::floor(x);
    y -= std::floor(y);
    
    // Кривые сглаживания
    double u = fade(x);
    double v = fade(y);
    
    // Хэши углов ячейки
    int A = p[X] + Y;
    int B = p[X + 1] + Y;
    
    // Интерполяция между углами
    double res = lerp(v,
        lerp(u, grad(p[A], x, y), grad(p[B], x - 1, y)),
        lerp(u, grad(p[A + 1], x, y - 1), grad(p[B + 1], x - 1, y - 1))
    );
    
    // Нормализация в диапазон [0, 1]
    return (res + 1.0) / 2.0;
}

double PerlinNoise::octavedNoise(double x, double y, int octaves, double persistence) const {
    double total = 0.0;
    double frequency = 1.0;
    double amplitude = 1.0;
    double maxValue = 0.0;
    
    for (int i = 0; i < octaves; i++) {
        total += noise(x * frequency, y * frequency) * amplitude;
        maxValue += amplitude;
        amplitude *= persistence;
        frequency *= 2.0;
    }
    
    return total / maxValue;
}
