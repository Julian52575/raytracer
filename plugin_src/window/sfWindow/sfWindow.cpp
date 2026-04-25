/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "sfWindow.hpp"

namespace RayTracer {

    SFWindowPlugin::SFWindowPlugin(void *lib_ptr) : APlugin(lib_ptr)
    {
        this->_window = std::make_unique<sf::RenderWindow>();
        sf::VideoMode videoMode(1980, 1080);
        sf::ContextSettings ctxSettings;

        ctxSettings.antialiasingLevel = 8;

        _window->create(
            videoMode,
            "RayTracer",
            sf::Style::Default,
            ctxSettings
        );
        _window->setFramerateLimit(60);
    }

    void
    SFWindowPlugin::runFrame(const std::shared_ptr<Image>& imageReference)
    {
        std::cout << "sfWindow" << std::endl;
    }
} //namespace

std::shared_ptr<RayTracer::SFWindowPlugin>
getPluginInstance(void *lib_ptr)
{
    return std::make_shared<RayTracer::SFWindowPlugin>(lib_ptr);
}

RayTracer::PLUGIN_TYPE
getPluginType(void)
{
    return RayTracer::PLUGIN_WINDOW;
}