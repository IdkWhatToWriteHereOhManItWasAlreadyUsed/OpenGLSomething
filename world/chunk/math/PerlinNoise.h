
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
public:
    double noise(double x, double y, double z) const;
    double octaveNoise(double x, double y, double z, int octaves = 4, double persistence = 0.5) const;
    // Стандартный шум

private:
    double pnoise(double x, double y, double z) const;
};