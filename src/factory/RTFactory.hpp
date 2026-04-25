/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** RTFactory
*/

#ifndef RTFACTORY_HPP_
    #define RTFACTORY_HPP_
    #include "ObjectFactory.hpp"
    #include "MaterialFactory.hpp"

namespace RayTracer {

    class Factory : public ObjectFactory, public MaterialFactory {
        public:
            Factory() = default;
            ~Factory() = default;

        protected:
        private:
    }; //class

}

#endif /* !RTFACTORY_HPP_ */
