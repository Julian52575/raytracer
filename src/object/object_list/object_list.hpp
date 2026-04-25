/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** object_list
*/

#ifndef OBJECT_LIST_HPP_
    #define OBJECT_LIST_HPP_
    #include <string>
    #include <vector>
    #include <memory>

    #include "../IObject.hpp"
    #include "../hitrecord.hpp"
    #include "../../utilities/interval/interval.hpp"
    #include "../../ray/ray.hpp"
    #include "../../material/IMaterial.hpp"
    #include "../../material/lambertian/lambertian.hpp"
    #include "../../material/dielectric/dielectric.hpp"
    #include "../../material/metal/metal.hpp"
    #include "../sphere/sphere.hpp"

namespace RayTracer {
/**
 * @ingroup Renderable_Objects
 * @brief Holds the list of renderable objects from a configuration file
 * @class ObjectList
 */
    class ObjectList {
        public:
            ObjectList();
            ~ObjectList();
            void dump(std::ostream& os);

        public:
            void
                addObject(std::shared_ptr<IObject>& object);
            void operator<<(std::shared_ptr<IObject>& obj);
            const std::vector<std::shared_ptr<IObject>>&
                getObjectVector(void) const;
            void operator=(const ObjectList& other);

        public:
            const std::shared_ptr<IObject>
                findHit(RayTracer::Ray& ray_to_update, RayTracer::Interval interval_to_look, RayTracer::HitRecord& record_to_update) const;

        private:
            std::vector<std::shared_ptr<IObject>> _list;

    }; //class

}

#endif /* !OBJECT_LIST_HPP_ */
