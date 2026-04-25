/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include <iostream>
#include <memory>
#include <SFML/Graphics.hpp>
#include <exception>

#include "../IWindow.hpp"
#include "../../APlugin.hpp"
#include "../../../src/vector3/vector3.hpp"
#include "../../../src/camera/camera.hpp"
#include "../../../src/object/sphere/sphere.hpp"
#include "../../../src/scene/scene.hpp"
#include "../../../src/material/lambertian/lambertian.hpp"
#include "../../../src/material/metal/metal.hpp"
#include "../../../src/material/dielectric/dielectric.hpp"

namespace RayTracer {
    using Color = Vector3;
/**
 * @ingroup Plugin
 * @brief Window made with the SFML library
 * @class SFWindowPlugin
 */
    extern "C" RayTracer::PLUGIN_TYPE getPluginType(void);
    extern "C" std::shared_ptr<IPlugin> getPluginInstance(void *lib_ptr);

    class SFWindowPlugin : public APlugin, IWindowPlugin {
        public:
            SFWindowPlugin(void *lib_ptr);
            ~SFWindowPlugin() = default;

        public:
            void
                runFrame(const std::shared_ptr<Image>& imageReference);

        private:
            std::unique_ptr<sf::RenderWindow> _window;
        
    };
}
