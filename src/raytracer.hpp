/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** raytracer
*/

#ifndef RAYTRACER_HPP_
    #define RAYTRACER_HPP_
    #include "vector3/vector3.hpp"
    #include "scene/scene.hpp"
    #include "object/object_list/object_list.hpp"
    #include "pluginList/pluginList.hpp"
    #include "image/image.hpp"
    #include "parsing/Parsing.hpp"

    #include <iostream>
    #include <iomanip>
    #include <ctime>
    #include <exception>

/**
* @defgroup World
* @brief Main module related to image computing thanks to class like RayTracer::Camera , RayTracer::Scene or RayTracer::Vector3
*/
/**
* @brief Main namespace for this project.
* @namespace RayTracer
*/
namespace RayTracer {
/**
* @brief Store RGB values in a RayTracer::Vector3
* @typedef Color
*/
    using Color = Vector3;

    class InvalidArgumentException : public std::exception {
        public:
            const char *what() { return "An invalid argument was passed to the program."; };
    };

    class RayTracerConfiguration {
        public:
            RayTracerConfiguration(const int argc, char * const *argv);
            ~RayTracerConfiguration() = default;

        public:
            const std::string&
                getOutputFile(void);
            std::shared_ptr<Scene>&
                getScene(void);
            bool
                getVerbose(void) const;

        private:
            std::shared_ptr<Scene> _scene = nullptr;
            void
                parseArgv(const int argc, char * const *argv);
            void
                setOutputFile(const std::string& fileName);
            std::string _outputFile = ""; 
            //std::ofstream _fileStream;
            void
                setConfiguration(const std::string& configuration_path);
            std::string _configurationPath = "";

        private:
            bool _verbose = false;
    };
/**
* @ingroup World
* @brief Main class for this project
* @class RayTracer::RayTracer
*/

    void print_usage(void);
/**
* @defgroup Exception
* @ingroup Exception
* @brief RayTracer running without any configuration provided
* @class NoConfigurationException
*/
    class NoConfigurationException : public std::exception {
        public:
            const char *what() { return "No configuration was provided."; };
    };  //NoConfiguration
    class RayTracer {
        public:
            RayTracer();
            RayTracer(RayTracerConfiguration& config);
            ~RayTracer();
        private:
            RayTracerConfiguration _configuration;
            std::shared_ptr<Scene>& _scene;
        public:
            void
                run(void);

    }; //class RayTracer
} //namespace

#endif /* !RAYTRACER_HPP_ */

