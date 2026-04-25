/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "interval.hpp"

namespace RayTracer {
    Interval::Interval()
        : min(+std::numeric_limits<double>::infinity()), max(-std::numeric_limits<double>::infinity())
    {
        // ...
    }

    Interval::Interval(double _min, double _max) : min(_min), max(_max)
    {
        // ...
    }

    double Interval::size() const
    {
        return max - min;
    }

    bool Interval::contains(double x) const
    {
        return min <= x && x <= max;
    }

    bool Interval::surrounds(double x) const
    {
        return min < x && x < max;
    }

    double Interval::clamp(double x) const
    {
        if (x < min)
            return min;

        if (x > max)
            return max;

        return x;
    }
}
