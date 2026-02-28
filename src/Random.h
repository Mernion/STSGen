#pragma once

#include <algorithm>
#include <random>
#include <vector>

class Random
{
public:
    explicit Random(int seed)
        : m_rng(static_cast<unsigned>(seed))
    {
    }

    int randInt(int lo, int hi)
    {
        return std::uniform_int_distribution<int>(lo, hi)(m_rng);
    }

    float randFloat(float lo = 0.f, float hi = 1.f)
    {
        return std::uniform_real_distribution<float>(lo, hi)(m_rng);
    }

    template<typename T>
    void shuffle(std::vector<T>& v)
    {
        for (int i = static_cast<int>(v.size()) - 1; i > 0; --i)
        {
            std::swap(v[i], v[randInt(0, i)]);
        }
    }

private:
    std::mt19937 m_rng;
};
