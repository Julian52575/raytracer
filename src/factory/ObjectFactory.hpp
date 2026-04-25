/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** ObjectFactory
*/

#ifndef OBJECTFACTORY_HPP_
    #define OBJECTFACTORY_HPP_
    #include <memory>
    #include <exception>
    #include "../object/IObject.hpp"

namespace RayTracer {

    class ObjectFactory {
        class ObjectFactoryBuildException : public std::exception {
            public:
                const char *what() { return "an error occured when build an object."; };
        };
        public:
            ObjectFactory() = default;
            ~ObjectFactory() = default;

        public:
            template <typename object_type, typename... _Args>
            std::shared_ptr<object_type>
                buildObject(_Args&&... arguments) {
                    std::shared_ptr<object_type> ptr = std::make_shared<object_type>( std::forward<_Args>(arguments)... );
                    if (ptr == nullptr)
                        throw ObjectFactoryBuildException();
                    return ptr;
                }


        protected:
        private:
    };
}

#endif /* !OBJECTFACTORY_HPP_ */
