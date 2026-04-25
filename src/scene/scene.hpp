/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../object/IObject.hpp"
#include "../camera/camera.hpp"
#include "../utilities/interval/interval.hpp"
#include "../object/object_list/object_list.hpp"
#include "../pluginList/pluginList.hpp"
#include "../image/image.hpp"

#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>
#include <thread>
#include <functional>
#include <unistd.h>

namespace RayTracer {
    using Color = Vector3;

    class SceneConfiguration {
    public:
        SceneConfiguration() = default;
        ~SceneConfiguration() = default;
        void dump(std::ostream& os)
        {
            os << "Scene configuration:\n";
            this->getCameraConfiguration().dump(os);
            this->_objectList->dump(os);
            os << "Atmosphere top color:\t" << this->getAtmosphereTopColor() << ".\n";
            os << "Atmosphere bottom color:\t" << this->getAtmosphereBottomColor() << ".\n";
            os << "Light Intensity:\t" << this->getAtmosphereLightIntensity() << ".\n";
            os << std::endl;
        };
    
    public:
        void setAtmosphereTopColor(Color color) { this->_atmosphereColorTop = color; };
        Color getAtmosphereTopColor(void) const { return this->_atmosphereColorTop; };

        void setAtmosphereBottomColor(Color color) { this->_atmosphereColorBottom = color; };
        Color getAtmosphereBottomColor(void) const { return this->_atmosphereColorBottom; };
    
        void setAtmosphereLightIntensity(double intensity) { this->_atmosphereLightIntensity = intensity; };
        double getAtmosphereLightIntensity(void) const { return this->_atmosphereLightIntensity; };

        void setCameraConfig(CameraConfiguration config) { this->_cameraConfig = config; };
        CameraConfiguration& getCameraConfiguration(void) { return this->_cameraConfig; };

        void setObjectList(std::shared_ptr<ObjectList>& objectList) { this->_objectList = objectList; };
        const std::shared_ptr<ObjectList>& getObjectList(void) const { return this->_objectList; };

        void setSceneName(const std::string& name) { this->_sceneName = name; };
        const std::string& getSceneName(void) const { return this->_sceneName; };

        void setThreadingState(bool state) { this->_threading = state; };
        bool getThreadingState(void) const { return this->_threading; };

    private:
        Color _atmosphereColorTop = Color(0.75f, 0.83f, 0.97f);
        Color _atmosphereColorBottom = Color(1.0f, 1.0f, 1.0f);
        double _atmosphereLightIntensity = 0.7;
        bool _threading = false;
        CameraConfiguration _cameraConfig;
        std::string _sceneName;

        std::shared_ptr<ObjectList> _objectList;
    };


    class NotEnoughThreadException : public std::exception {
        public:
            const char *what() { return "Not enough thread are available to render the scene concurently."; };
    };

/**
* @ingroup Scenery
* @brief Holds the RayTracer::Camera, the objets list and the sf::Image buffer.
* @class RayTracer::Scene
*/
    class Scene {
        public:
            Scene();
            Scene(SceneConfiguration sceneConfig);
            ~Scene();
        public:
            void
                setConfiguration(SceneConfiguration SceneConfig);
        
        public:
            void render(bool verbose = false);
            void renderColor(int x, int y, const Color &pixelColor);
            bool hits(Ray &ray, Interval ray_t, HitRecord &record);
            bool
                isImageComplete(void) const;

        private:
            void
                printCompletion(void);
            void
                renderFromTo(std::size_t beginX, std::size_t beginY, std::size_t endX, std::size_t endY);
            bool
                threadFinished(void) const;

        private:
            double linearToGamma(double linearComponent);
            Color rayColor(Ray &ray, int depth, Color &incomingLight);
    
        private:
            Color _atmosphereColorTop;
            Color _atmosphereColorBottom;
            double _atmosphereLightIntensity;
            std::string _sceneName;
            std::size_t _lastCompletion = 0;
            bool _threading = false;
            std::vector<std::thread*> _threadList;

        private:
            std::shared_ptr<Image> _image;
            std::shared_ptr<Camera> _camera;
            std::shared_ptr<PluginList> _plugin_list;
            std::shared_ptr<ObjectList> _objects_list;

    };
}
