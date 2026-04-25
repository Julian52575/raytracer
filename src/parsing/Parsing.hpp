/*
** EPITECH PROJECT, 2024
** OOP-raytracer
** File description:
** Parsing
*/

#pragma once
#include <libconfig.h++>
#include <fstream>
#include <iostream>
#include <vector>
#include "../scene/scene.hpp"

#include "../object/object_list/object_list.hpp"

#include "../pluginList/pluginList.hpp"

#include "../material/materialList/materialList.hpp"
#include "../material/dielectric/dielectric.hpp"
#include "../material/lambertian/lambertian.hpp"
#include "../material/metal/metal.hpp"

#include "../factory/RTFactory.hpp"


namespace RayTracer {
    using Color = Vector3;

    class MissingParameterException : public std::exception {
        public:
            const char *what() { return "An parameter is missing in the configuration file."; };
    };
    class UnknowParameterException : public std::exception {
        public:
            const char *what() { return "An unknow parameter was found when parsing the configuration file."; };
    };
    class NoMaterialException : public std::exception {
        public:
            const char *what() { return "No material was defined in the configuration file."; };
    };
    class InvalidParameterTypeException : public std::exception {
        public:
            const char *what() { return "An invalid type was provided for an argument."; };
    };
    class NoPrimitiveException : public std::exception {
        public:
            const char *what() { return "No object was defined in the configuration file."; };
    };
    class NoSceneException : public std::exception {
        public:
            const char *what() { return "The scene was not defined in the configuration file."; };
    };

    class Parsing {
    public:
        Parsing(const std::string& filename);
        ~Parsing();
        void dump(std::ostream& os);

    public:
        const SceneConfiguration&
            getSceneConfiguration(void) const;

    private:
        libconfig::Config _config;
        Factory _factory;
        std::unique_ptr<MaterialList> _materialList;
        std::shared_ptr<ObjectList> _objectList;
        std::shared_ptr<PluginList> _pluginList;

    private:
        SceneConfiguration _sceneConfig;
        Vector3 cameraPosition;
        Vector3 cameraRotation;
        std::size_t _sceneWidth;
        std::size_t _sceneHeight;
        float fieldOfView;

    private:
        Color atmosphereColorTop;
        Color atmosphereColorBottom;
        Color atmosphereLightIntensity;

    private:
        float ambientLight;
        float diffuseLight;
        std::vector<Vector3> pointLights;
        std::vector<Vector3> directionalLights;

    private:
        void
            parseCamera(void);
        void
            parseScene(void);
        void
            parseMaterials(const libconfig::Setting& scene);
        void
            parsePrimitives(const libconfig::Setting& scene);

    };

}