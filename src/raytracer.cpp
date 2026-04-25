/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** raytracer
*/
#include "raytracer.hpp"


namespace RayTracer {

    RayTracerConfiguration::RayTracerConfiguration(const int argc, char * const *argv)
    {
        this->parseArgv(argc, argv);
    }

    void
    RayTracerConfiguration::parseArgv(const int argc, char * const *argv)
    {
        std::string current = "";

        for (int i = 1; i < argc; i++) {
            current = argv[i];
            if (current[0] != '-') {
                this->setConfiguration(current);
                continue;
            }

            if (current == "--verbose") {
                this->_verbose = true;
                continue;
            }
            std::cerr << "Error:\tUnrecognized argument " << current << "." << std::endl;
            throw InvalidArgumentException();
            if (this->_scene == nullptr) {
                std::cerr << "Error:\tNo configuration file was provided." << std::endl;
                throw NoConfigurationException();
            }
        }
    }
    void
    RayTracerConfiguration::setOutputFile(const std::string& fileName)
    {
        this->_outputFile = fileName;
    }
    const std::string&
    RayTracerConfiguration::getOutputFile(void)
    {
        return this->_outputFile;
    }

    void
    RayTracerConfiguration::setConfiguration(const std::string& configuration_path)
    {
        this->_configurationPath = configuration_path;
        Parsing parser = Parsing(this->_configurationPath);
        SceneConfiguration sceneConfig = parser.getSceneConfiguration();
        this->_scene = std::make_shared<Scene>(sceneConfig);
    }

    std::shared_ptr<Scene>&
    RayTracerConfiguration::getScene(void)
    {
        return this->_scene;
    }
    bool
    RayTracerConfiguration::getVerbose(void) const
    {
        return this->_verbose;
    }
//
    void print_usage(void)
    {
        std::cout << "Raytracer:\t3-D Computer Graphics.\n";
        std::cout << "USAGE:\t./raytracer <options> <configuration_file>\n";
        std::cout << "\t--verbose\t\t\t\tenable process progresion printing.\n";
        std::cout << "\n©2024 Pierre-Nicolas Picot  Julian Bottiglione  Julian Crauzat  Aubin Bosquet\n";
    }


//
    RayTracer::RayTracer() : _configuration(0, NULL), _scene(this->_configuration.getScene())
    {
        srand(time(NULL));
        //this->_plugin_list->addPlugin("plugin/sfWindow.so");
    }

    RayTracer::RayTracer(RayTracerConfiguration& config) : _configuration(config), _scene(this->_configuration.getScene())
    {
        srand(time(NULL));
        //this->_plugin_list->addPlugin("plugin/sfWindow.so");
    }

    RayTracer::~RayTracer()
    {
    }
    
    void
    RayTracer::run(void)
    {
        this->_scene->render(this->_configuration.getVerbose());
    }
}
