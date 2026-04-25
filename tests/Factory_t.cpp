/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** Factory_t
*/
#include <memory>
#include <cassert>
#include "../src/factory/ObjectFactory.hpp"
#include "../src/factory/RTFactory.hpp"
#include "../src/object/sphere/sphere.hpp"
#include "../src/material/metal/metal.hpp"

int main(void)
{
    RayTracer::Factory factory = RayTracer::Factory();
    RayTracer::Vector3 white = {255, 255, 255};
    RayTracer::Vector3 pos = {0, 1, 2};
    std::shared_ptr<RayTracer::Metal> metal = factory.buildMaterial<RayTracer::Metal>(white, 1.0);
    std::shared_ptr<RayTracer::Sphere> sph = factory.buildObject<RayTracer::Sphere>(pos, 5.0, metal);

    assert(sph != nullptr);
    assert(metal != nullptr);
    metal->setEmission(white, 15.0);
    assert(metal->getEmissionIntensity() == 15.0);
    return 0;
}
