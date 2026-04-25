/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** APlugin
*/

#ifndef APLUGIN_HPP_
    #define APLUGIN_HPP_
    #include "IPlugin.hpp"
    #include <string>
    #include <dlfcn.h>
    #include <memory>

namespace RayTracer {

/**
 * @ingroup Plugin
 * @brief Abstract class to implement plugins
 * @class APlugin
 */
    class APlugin : public IPlugin{
            private:
                void *_lib_ptr = NULL;
            public:
                APlugin(void *lib_ptr);
                ~APlugin();
                
        };  //class IPlugin

}   //namespace RT

#endif /* !APLUGIN_HPP_ */
