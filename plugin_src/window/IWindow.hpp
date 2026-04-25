/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** IWindow
*/

#ifndef IWINDOW_HPP_
    #define IWINDOW_HPP_
    #include "../IPlugin.hpp"
    #include "../../src/image/image.hpp"

namespace RayTracer {
/**
 * @ingroup Plugin
 * @brief Interface to implement windows plugins
 * @class IWindowPlugin
 */
    class IWindowPlugin : public IPlugin {
        public:
            virtual ~IWindowPlugin() = default;

        public:
            virtual void
                runFrame(const std::shared_ptr<Image>& imageReference) = 0;

        protected:
        private:
    };

}
#endif /* !IWINDOW_HPP_ */
