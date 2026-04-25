/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "sphere.hpp"

namespace RayTracer {
    Sphere::Sphere(Vector3 position, double radius, std::shared_ptr<IMaterial> material)
    {
        Transform &transform = this->getTransform();

        transform.setPosition(position);
        transform.setRadius(fmax(0, radius));

        this->_material = material;
    }

    bool Sphere::hits(Ray &ray, Interval ray_t, HitRecord &record)
    {
        Transform &transform = this->getTransform();
        Vector3 oc = transform.position - ray.origin;
        auto a = ray.direction.lengthSquared();
        auto h = ray.direction.dot(oc);
        auto c = oc.lengthSquared() - transform.radius * transform.radius;
        auto discriminant = h * h - a * c;

        if (discriminant < 0)
            return false;

        auto sqrtd = sqrt(discriminant);
        auto root = (h - sqrtd) / a;

        if (!ray_t.surrounds(root)) {
            root = (h + sqrtd) / a;

            if (!ray_t.surrounds(root))
                return false;
        }

        record.t = root;
        record.point = ray.at(record.t);
        record.material = this->_material;

        Vector3 outwardNormal = (record.point - transform.position) / transform.radius;

        record.setFaceNormal(ray, outwardNormal);

        return true;
    }
}
