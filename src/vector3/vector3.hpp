/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../utilities/random/random.hpp"

#include <iostream>
#include <cmath>
#include <exception>

namespace RayTracer {

    class DivindingByZeroException : public std::exception {
        public:
            const char *what() { return "Vector was divided by zero."; };
    };

/**
 * @ingroup World
* @brief Vector composed of 3 double.
* @class Vector3.
*/
    class Vector3 {
        public:
            Vector3();
            Vector3(double _x, double _y, double _z);
            ~Vector3() = default;

        public:
            std::string
                to_string(void);

        public:
            Vector3 operator+(Vector3 other);
            Vector3 operator-(Vector3 other);
            Vector3 operator*(Vector3 other);
            Vector3 operator/(Vector3 other);
            void operator+=(Vector3 other);
            void operator-=(Vector3 other);
            void operator*=(Vector3 other);
            void operator/=(Vector3 other);

        public:
            Vector3 operator+(double value);
            Vector3 operator-(double value);
            Vector3 operator*(double value);
            Vector3 operator/(double value);
            void operator+=(double value);
            void operator-=(double value);
            void operator*=(double value);
            void operator/=(double value);

        public:
            bool operator==(const Vector3& other);


        public:
            double length();
            double lengthSquared();
            double dot(Vector3 &other);
            Vector3 normalize();
            static Vector3 cross(Vector3 u, Vector3 v);
            static Vector3 unitVector(Vector3 v);
            static Vector3 random();
            static Vector3 random(double min, double max);
            static Vector3 randomInUnitSphere();
            static Vector3 randomUnitSphereVector();
            static Vector3 randomOnHemisphere(Vector3 &normal);
            bool nearZero() const;
            static Vector3 reflect(Vector3 &v, Vector3 &n);
            static Vector3 refract(Vector3 &uv, Vector3 &n, double etaiOverEtat);
            double distanceTo(Vector3 &other);

        public:
            double x;
            double y;
            double z;
    };

    std::ostream &operator<<(std::ostream &os, Vector3 const &vector);
}
