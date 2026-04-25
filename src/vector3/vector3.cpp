/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "vector3.hpp"

namespace RayTracer {
    Vector3::Vector3()
    {
        this->x = 0;
        this->y = 0;
        this->z = 0;
    }

    Vector3::Vector3(double _x, double _y, double _z) : x(_x), y(_y), z(_z)
    {
        // ...
    }

    RayTracer::Vector3 Vector3::operator+(RayTracer::Vector3 other)
    {
        return Vector3(
            this->x + other.x,
            this->y + other.y,
            this->z + other.z
        );
    }

    RayTracer::Vector3 Vector3::operator-(RayTracer::Vector3 other)
    {
        return Vector3(
            this->x - other.x,
            this->y - other.y,
            this->z - other.z
        );
    }

    RayTracer::Vector3 Vector3::operator*(RayTracer::Vector3 other)
    {
        return Vector3(
            this->x * other.x,
            this->y * other.y,
            this->z * other.z
        );
    }

    RayTracer::Vector3 Vector3::operator/(RayTracer::Vector3 other)
    {
        return Vector3(
            this->x / other.x,
            this->y / other.y,
            this->z / other.z
        );
    }

    void Vector3::operator+=(RayTracer::Vector3 other)
    {
        this->x += other.x;
        this->y += other.y;
        this->z += other.z;
    }

    void Vector3::operator-=(RayTracer::Vector3 other)
    {
        this->x -= other.x;
        this->y -= other.y;
        this->z -= other.z;
    }

    void Vector3::operator*=(RayTracer::Vector3 other)
    {
        this->x *= other.x;
        this->y *= other.y;
        this->z *= other.z;
    }

    void Vector3::operator/=(RayTracer::Vector3 other)
    {
        this->x /= other.x;
        this->y /= other.y;
        this->z /= other.z;
    }

    RayTracer::Vector3 Vector3::operator+(double value)
    {
        return Vector3(
            this->x + value,
            this->y + value,
            this->z + value
        );
    }

    RayTracer::Vector3 Vector3::operator-(double value)
    {
        return Vector3(
            this->x - value,
            this->y - value,
            this->z - value
        );
    }

    RayTracer::Vector3 Vector3::operator*(double value)
    {
        return Vector3(
            this->x * value,
            this->y * value,
            this->z * value
        );
    }

    RayTracer::Vector3 Vector3::operator/(double value)
    {
        return Vector3(
            this->x / value,
            this->y / value,
            this->z / value
        );
    }

    void Vector3::operator+=(double value)
    {
        this->x += value;
        this->y += value;
        this->z += value;
    }

    void Vector3::operator-=(double value)
    {
        this->x -= value;
        this->y -= value;
        this->z -= value;
    }

    void Vector3::operator*=(double value)
    {
        this->x *= value;
        this->y *= value;
        this->z *= value;
    }

    void Vector3::operator/=(double value)
    {
        if (value == 0)
            throw DivindingByZeroException();
        this->x /= value;
        this->y /= value;
        this->z /= value;
    }

    bool Vector3::operator==(const Vector3& other)
    {
        if (this->x != other.x)
            return false;
        if (this->y != other.y)
            return false;
        if (this->z != other.z)
            return false;
        return true;
    }

    std::string
    Vector3::to_string(void)
    {
        int redD = this->x <= 255 ? this->x : 255;
        int greenD = this->y <= 255 ? this->x : 255;
        int blueD = this->z <= 255 ? this->x : 255;

        std::string red = std::to_string(redD);
        std::string green = std::to_string(greenD);
        std::string blue = std::to_string(blueD);

        return(red + green + blue);
    }


    double Vector3::lengthSquared()
    {
        return this->x * this->x + this->y * this->y + this->z * this->z;
    }

    double Vector3::length()
    {
        return sqrt(this->lengthSquared());
    }

    double Vector3::dot(Vector3 &other)
    {
        return (this->x * other.x) + (this->y * other.y) + (this->z * other.z);
    }

    Vector3 Vector3::normalize()
    {
        double length = this->length();

        if (length != 0)
            return Vector3(this->x / length, this->y / length, this->z / length);

        return Vector3();
    }

    Vector3 Vector3::cross(Vector3 u, Vector3 v)
    {
        return Vector3(
            u.y * v.z - u.z * v.y,
            u.z * v.x - u.x * v.z,
            u.x * v.y - u.y * v.x
        );
    }

    Vector3 Vector3::unitVector(Vector3 v)
    {
        double length = v.length();

        if (length != 0)
            return v / length;

        return v;
    }

    Vector3 Vector3::random()
    {
        return Vector3(randomDouble(), randomDouble(), randomDouble());
    }

    Vector3 Vector3::random(double min, double max)
    {
        return Vector3(
            randomDouble(min, max),
            randomDouble(min, max),
            randomDouble(min, max)
        );
    }

    Vector3 Vector3::randomInUnitSphere()
    {
        while (true) {
            auto p = Vector3::random(-1, 1);

            if (p.lengthSquared() < 1)
                return p;
        }
    }

    Vector3 Vector3::randomUnitSphereVector()
    {
        return unitVector(randomInUnitSphere());
    }

    Vector3 Vector3::randomOnHemisphere(Vector3 &normal)
    {
        Vector3 onUnitSphere = randomUnitSphereVector();

        if (onUnitSphere.dot(normal) > 0)
            return onUnitSphere;

        return onUnitSphere * (-1);
    }

    bool Vector3::nearZero() const
    {
        double epsilon = 1e-8;

        return (std::fabs(this->x) < epsilon) && (std::fabs(this->y) < epsilon) && (std::fabs(this->z) < epsilon);
    }

    Vector3 Vector3::reflect(Vector3 &v, Vector3 &n)
    {
        return v - (n * v.dot(n) * 2);
    }

    Vector3 Vector3::refract(Vector3 &uv, Vector3 &n, double etaiOverEtat)
    {
        Vector3 ruv = uv * (-1);
        double cosTheta = fmin(ruv.dot(n), 1.0f);
        Vector3 rayOutPerpendicular = (uv + (n * cosTheta)) * etaiOverEtat;
        Vector3 rayOutParallel = n * (-sqrt(std::fabs(1.0f - rayOutPerpendicular.lengthSquared())));

        return rayOutPerpendicular + rayOutParallel;
    }

    double Vector3::distanceTo(Vector3 &other)
    {
        return sqrt(pow(other.x - this->x, 2) + pow(other.y - this->y, 2) + pow(other.z - this->z, 2));
    }

    std::ostream &operator<<(std::ostream &os, Vector3 const &vector)
    {
        return os << "(" << vector.x << ", " << vector.y << ", " << vector.z << ")";
    }
}
