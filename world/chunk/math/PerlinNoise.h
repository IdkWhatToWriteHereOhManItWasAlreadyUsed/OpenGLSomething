#pragma once

#include <vector>

class PerlinNoise
{
private:
    std::vector<int> p;

    double fade(double t) const;
    double lerp(double t, double a, double b) const;
    double grad(int hash, double x, double y, double z) const;

public:
    PerlinNoise(unsigned int seed = 0);

    // Стандартный шум
    double noise(double x, double y, double z) const;
};