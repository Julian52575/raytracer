/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "IObject.hpp"

namespace RayTracer {
/**
* @ingroup Renderable_Objects
* @brief Abstract class for objects like RayTracer::Sphere
* @class AObject
*/
    class AObject: public IObject {
        public:
            AObject();
            AObject(Transform &transform);
            ~AObject() = default;

        public:
            Transform &getTransform();

        private:
            Transform _transform;

        protected:
            std::shared_ptr<IMaterial> _material;
    };
}
