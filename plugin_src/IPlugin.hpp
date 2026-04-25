/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** IPlugin
*/

#ifndef IPLUGIN_HPP_
    #define IPLUGIN_HPP_
    #include <memory>

namespace RayTracer {
    enum PLUGIN_TYPE {
        PLUGIN_UNKNOW,
        PLUGIN_WINDOW
    };

/**
 * @defgroup Plugin
 * @ingroup Plugin
 * @brief Interface to follow to implement plugins
 * @class IPlugin
 */
    class IPlugin {
        public:
            virtual ~IPlugin() = 0;
        };  //class IPlugin

}   //namespace RT

#endif /* !IPLUGIN_HPP_ */
