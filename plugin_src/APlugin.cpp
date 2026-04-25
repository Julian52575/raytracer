/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** APlugin
*/

#include "APlugin.hpp"

namespace RayTracer {

    APlugin::APlugin(void *lib_ptr) : _lib_ptr(lib_ptr)
    {
    }

    APlugin::~APlugin()
    {
        dlclose(this->_lib_ptr);
    }
}