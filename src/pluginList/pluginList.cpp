/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** pluginList
*/
#include "pluginList.hpp"


namespace RayTracer
{
    PluginList::PluginList()
    {
    }

    PluginList::~PluginList()
    {
    }

    bool
    PluginList::validLib(void *lib, const std::string& path) const
    {
        if (lib == NULL) {
            printf("%s\n", dlerror());
            std::cout << "Error:\tCannot open plugin " << path << "." << std::endl;
            return false;
        }
        if (dlsym(lib, "getPluginType") == NULL) {
            std::cout << "Error:\tCannot find symbol \'getPluginType\' for plugin " << path << "." << std::endl;
            return false;
        }
        if (dlsym(lib, "getPluginInstance") == NULL) {
            std::cout << "Error:\tCannot find symbol \'getPluginInstance\' for plugin " << path << "." << std::endl;
            return false;
        }
        return true;
    }

    void    //      Path example:   ./plugin/window/sfWindow.so
    PluginList::addPlugin(const std::string& path)
    {
        PLUGIN_TYPE (*typer) (void) = NULL;
        void *lib = dlopen(path.c_str(), RTLD_NOW);

        if (this->validLib(lib, path) == false) {
            if (lib != NULL)
                dlclose(lib);
            throw InvalidPluginException();
        }
        //  TYPE
        typer = (PLUGIN_TYPE (*) (void) ) dlsym(lib, "getPluginType");
        PLUGIN_TYPE type = typer();
        switch (type) {
            case PLUGIN_WINDOW :
                return this->setWindowPlugin(lib);
            default:
                dlclose(lib);
                throw UnknowPluginException();
                break;
        }
    }
    void PluginList::operator<<(const std::string& plugin_path)
    {
        this->addPlugin(plugin_path);
    }

    void
    PluginList::setWindowPlugin(void *lib)
    {
        if (this->_window_plugin != nullptr)
            throw DuplicateWindowPluginException();

        std::shared_ptr<IWindowPlugin> (*getInstance) (void *) = NULL; 
        getInstance = ( std::shared_ptr<IWindowPlugin> (*) (void *) ) dlsym(lib, "getPluginInstance");
        this->_window_plugin = getInstance(lib);
    }

    void
    PluginList::runWindowPlugin(const std::shared_ptr<Image>& imageReference)
    {
        if (this->_window_plugin == nullptr)
            return;
        return this->_window_plugin->runFrame(imageReference);
    }

} // namespace name
