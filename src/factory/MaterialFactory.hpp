/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** MaterialFactory
*/

#ifndef MATERIALFACTORY_HPP_
    #define MATERIALFACTORY_HPP_
    #include <memory>
    #include "../material/IMaterial.hpp"

namespace RayTracer {

    class MaterialFactory {
        class ObjectFactoryBuildException : public std::exception {
            public:
                const char *what() { return "an error occured when build a material."; };
        };
        public:
            MaterialFactory() = default;
            ~MaterialFactory() = default;

        public:
            template <typename material_type, typename... _Args>
            std::shared_ptr<material_type>
                buildMaterial(_Args&&... arguments) {
                    std::shared_ptr<material_type> ptr = std::make_shared<material_type>( std::forward<_Args>(arguments)... );
                    if (ptr == nullptr)
                        throw ObjectFactoryBuildException();
                    return ptr;
                }

        protected:
        private:
    }; //class

}
#endif /* !MATERIALFACTORY_HPP_ */
