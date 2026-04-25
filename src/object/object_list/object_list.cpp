/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** object_list
*/

#include "object_list.hpp"

namespace RayTracer {

    void ObjectList::dump(std::ostream& os)
    {
        os << "Object list of length " << this->_list.size() << ":\n";
        for (auto &obj : this->_list) {
            os << "Object at pointer -0x" << &obj << "-.\n";
        }
        os << std::endl;
    }

    ObjectList::ObjectList()
    {
    }

    ObjectList::~ObjectList()
    {

    }

    const std::shared_ptr<IObject>
    ObjectList::findHit(RayTracer::Ray& ray, RayTracer::Interval interv, RayTracer::HitRecord& hitRec) const
    {
        HitRecord tmpRecord;
        double closest = interv.max;

        for (const auto &object : this->_list) {
            if (object->hits(ray, interv, tmpRecord)) {
                hitRec = tmpRecord;
                closest = tmpRecord.t;
                return object;
            }
        }
        closest += closest - closest;
        return nullptr;
    }

    const std::vector<std::shared_ptr<IObject>>&
    ObjectList::getObjectVector(void) const
    {
        return this->_list;
    }

    void
    ObjectList::addObject(std::shared_ptr<IObject>& obj)
    {
        this->_list.push_back(obj);
    }
    void ObjectList::operator<<(std::shared_ptr<IObject>& obj)
    {
        this->addObject(obj);
    }

    void ObjectList::operator=(const ObjectList& other)
    {
        this->_list.clear();
        this->_list = other.getObjectVector();
    }
}
        /*
        Color groundColor(0.8, 0.8, 0);
        auto groundMaterial = std::make_shared<Lambertian>(groundColor);

        Color normalColor(0.3, 0.3, 0.5);
        auto normalMaterial = std::make_shared<Lambertian>(normalColor);

        Color mirrorColor(0.8, 0.8, 0.8);
        auto mirrorMaterial = std::make_shared<Metal>(mirrorColor, 0.9f);

        Color lightColor(1.0f, 1.0f, 1.0f);
        auto lightMaterial = std::make_shared<Lambertian>(lightColor);
        Color lightMaterialEmissionColor(1.0, 1.0, 1.0);
        lightMaterial->setEmission(lightMaterialEmissionColor, 1.0f);

        auto glassMaterial = std::make_shared<Dielectric>(1.0f, Color(200, 240, 150));

        _list.push_back(
            std::make_shared<Sphere>(Vector3(0, 0, -150), 60, mirrorMaterial)
        );

        _list.push_back(
            std::make_shared<Sphere>(Vector3(-120, 0, -150), 60, normalMaterial)
        );
        _list.push_back(
            std::make_shared<Sphere>(Vector3(0, 230, -150), 40, lightMaterial)
        );


        _list.push_back(
            std::make_shared<Sphere>(Vector3(120, 0, -150), 60, normalMaterial)
        );

        _list.push_back(
            std::make_shared<Sphere>(Vector3(-350, 0, -150), 90, mirrorMaterial)
        );

        _list.push_back(
            std::make_shared<Sphere>(Vector3(350, 0, -150), 90, mirrorMaterial)
        );

        _list.push_back(
            std::make_shared<Sphere>(Vector3(0, -630, -650), 800, groundMaterial)
        );

        _list.push_back(
            std::make_shared<Sphere>(Vector3(-240, 0, -50), 60, glassMaterial)
        );
        */