/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "hitrecord.hpp"

namespace RayTracer {
    HitRecord::HitRecord()
    {
        this->t = 0;
        this->frontFace = false;
    }

    HitRecord::HitRecord(Vector3 _point, Vector3 _normal, double _t)
        : point(_point), normal(_normal), t(_t)
    {
        // ...
    }

    void HitRecord::setFaceNormal(Ray &ray, Vector3 &outwardNormal)
    {
        this->frontFace = ray.direction.dot(outwardNormal) < 0;
        this->normal = this->frontFace ? outwardNormal : (outwardNormal * (-1));
    }
}
