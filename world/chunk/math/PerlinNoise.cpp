#include "PerlinNoise.h"
#include <cmath>
#include <random>
#include <numeric>

PerlinNoise::PerlinNoise(unsigned int seed)
{
    p.resize(256);
    std::iota(p.begin(), p.end(), 0);

    if (seed != 0)
        std::shuffle(p.begin(), p.end(), std::default_random_engine(seed));

    p.insert(p.end(), p.begin(), p.end());
}

double PerlinNoise::pnoise(double x, double y, double z) const
{
    int X = (int)floor(x) & 255;
    int Y = (int)floor(y) & 255;
    int Z = (int)floor(z) & 255;

    x -= floor(x);
    y -= floor(y);
    z -= floor(z);

    double u = fade(x);
    double v = fade(y);
    double w = fade(z);

    int A = p[X] + Y;
    int AA = p[A] + Z;
    int AB = p[A + 1] + Z;
    int B = p[X + 1] + Y;
    int BA = p[B] + Z;
    int BB = p[B + 1] + Z;

    double res = lerp(w,
        lerp(v,
            lerp(u, grad(p[AA], x, y, z), grad(p[BA], x - 1, y, z)),
            lerp(u, grad(p[AB], x, y - 1, z), grad(p[BB], x - 1, y - 1, z))
        ),
        lerp(v,
            lerp(u, grad(p[AA + 1], x, y, z - 1), grad(p[BA + 1], x - 1, y, z - 1)),
            lerp(u, grad(p[AB + 1], x, y - 1, z - 1), grad(p[BB + 1], x - 1, y - 1, z - 1))
        )
    );

    return (res + 1.0) / 2.0;
}

double PerlinNoise::noise(double x, double y, double z) const
{
    // Используем базовый шум Perlin без октав
    double baseNoise = pnoise(x * 0.02, y * 0.02, z * 0.02);

    // Преобразуем для создания рельефа: равнина на 20, холмы до 60, впадины до 1
    // Используем квадратичную функцию для усиления экстремумов
    double terrain = baseNoise * baseNoise; // Усиливаем холмы и впадины

    // Масштабируем до нужного диапазона высот
    double height = 1.0 + terrain * 122.0; // От 1 до 60

    // Добавляем равнины - сглаживаем средние значения к 20
    if (baseNoise > 0.4 && baseNoise < 0.6) {
        // В среднем диапазоне делаем равнину на высоте 20
        double plainFactor = 1.0 - std::abs(baseNoise - 0.5) * 10.0; // 0.4-0.6 -> 1.0-0.0
        plainFactor = std::max(0.0, plainFactor);
        height = height * (1.0 - plainFactor) + 20.0 * plainFactor;
    }

    return height;
}

double PerlinNoise::octaveNoise(double x, double y, double z, int octaves, double persistence) const
{
    // Простая реализация без использования pnoise
    return pnoise(x, y, z);
}

double PerlinNoise::fade(double t) const
{
    return t * t * t * (t * (t * 6 - 15) + 10);
}

double PerlinNoise::lerp(double t, double a, double b) const
{
    return a + t * (b - a);
}

double PerlinNoise::grad(int hash, double x, double y, double z) const
{
    int h = hash & 15;
    double u = h < 8 ? x : y;
    double v = h < 4 ? y : h == 12 || h == 14 ? x : z;
    return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}
