/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../vector3/vector3.hpp"
#include "../ray/ray.hpp"
#include "../material/IMaterial.hpp"

#include <memory>

namespace RayTracer {
    class IMaterial;

/**
* @ingroup Renderable_Objects
* @brief Abstract class for objects like RayTracer::Sphere
* @class AObject
*/
    class HitRecord {
        public:
            HitRecord();
            HitRecord(Vector3 _point, Vector3 _normal, double _t);
            ~HitRecord() = default;

        public:
            void setFaceNormal(Ray &ray, Vector3 &outwardNormal);

        public:
            Vector3 point;
            Vector3 normal;
            std::shared_ptr<IMaterial> material;
            double t;
            bool frontFace;
    };
}
