/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** pluginList
*/

#ifndef PLUGINLIST_HPP_
    #define PLUGINLIST_HPP_
    #include "../../plugin_src/IPlugin.hpp"
    #include "../../plugin_src/window/IWindow.hpp"

    #include <string>
    #include <vector>
    #include <memory>
    #include <dlfcn.h>
    #include <iostream>
    #include <exception>

namespace RayTracer {

    class DuplicateWindowPluginException : public std::exception {
        public:
            const char *what() { return "Duplicate window plugin."; };
    };
    class UnknowPluginException : public std::exception {
        public:
            const char *what() { return "Unknow plugin."; };
    };
    class InvalidPluginException : public std::exception {
        public:
            const char *what() { return "Invalid plugin."; };
    };
    class PluginList {
        public:
            PluginList();
            ~PluginList();

        public:
            void
                addPlugin(const std::string& path);
            void operator<<(const std::string& plugin_path);

        public:
            void
                runWindowPlugin(const std::shared_ptr<Image>& imageReference);

        private:
            std::vector<std::shared_ptr<IPlugin>> _list;
        private:
            bool
                validLib(void *lib, const std::string& path) const;
        private:
            void
                setWindowPlugin(void *lib);
            std::shared_ptr<IWindowPlugin> _window_plugin = nullptr;

    }; //class

}


#endif /* !PLUGINLIST_HPP_ */
