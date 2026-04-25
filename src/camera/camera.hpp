/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#pragma once

#include "../ray/ray.hpp"
#include "../utilities/random/random.hpp"
#include "../rectangle3d/rectangle3d.hpp"

namespace RayTracer {

    class CameraConfiguration {
        public:
            CameraConfiguration() = default;
            ~CameraConfiguration() = default;
            void dump(std::ostream& os)
            {
                os << "Camera configuration:\n";
                os << "Origin:\t" << this->_origin << ".\n";
                os << "Fov:\t" << this->_fov << ".\n";
                os << "Max Depth:\t" << this->_maxDepth << ".\n";
                os << "Noise reduction:\t" << this->_samplesPerPixel << ".\n";
                os << "Focal Length:\t" << this->_focalLength << ".\n";
                os << "Viewport Height:\t" << this->_viewportHeight << ".\n";
                os << "Resolution:\t(" << this->_resolutionX << "x, " << this->_resolutionY << "y).\n";
                os << "Rotation:\t" << this->_rotation << ".\n";
                os << std::endl;
            };

        public:
            void setOrigin(Vector3 origin) { this->_origin = origin; };
            Vector3 getOrigin(void) const { return this->_origin; };
        
            void setFov(float fov) { this->_fov = fov; };
            float getFov(void) const { return this->_fov; };

            void setMaxDepth(int maxDepth) { this->_maxDepth = maxDepth; };
            int getMaxDepth(void) const { return this->_maxDepth; };

            void setSamplesPerPixel(int value) { this->_samplesPerPixel = value; this->_pixelSamplesScale = 1.0f / this->_samplesPerPixel; };
            int getSamplesPerPixel(void) const { return this->_samplesPerPixel; };
            double getPixelSamplesScale(void) const { return this->_pixelSamplesScale; };

            void setViewportHeight(float value) { this->_viewportHeight = value; };
            float getViewportHeight(void) const { return this->_viewportHeight; };

            void setFocalLength(float length) { this->_focalLength = length; };
            float getFocalLength(void) const { return this->_focalLength; };

            void setResolutionX(std::size_t resolution) { this->_resolutionX = resolution; };
            std::size_t getResolutionX(void) const { return this->_resolutionX; };

            void setResolutionY(std::size_t resolution) { this->_resolutionY = resolution; };
            std::size_t getResolutionY(void) const { return this->_resolutionY; };

            void setRotation(Vector3 rotation) { this->_rotation = rotation; };
            Vector3 getRotation(void) const { return this->_rotation; };

        private:
            Vector3 _origin = {0, 0, 1100.0};
            Vector3 _rotation = {0, 0, 0};
            float _fov = 30.0f;
            int _maxDepth = 40;
            int _samplesPerPixel = 25;
            double _pixelSamplesScale = 1.0f / 25;
            float _viewportHeight = 2.0f;
            float _focalLength = 50.0f;
            std::size_t _resolutionX = 1920;
            std::size_t _resolutionY = 1080;
    };

/**
 * @ingroup World
 * @brief Holds the camera settings and methods for rendering objects.
 * @class Camera
 */
    class Camera {
        public:
            Camera();
            Camera(const CameraConfiguration& config);
            ~Camera() = default;
        private:
            void
                setConfiguration(const CameraConfiguration& config);

        public:
            Ray projectRay(int x, int y) const;
            Vector3 sampleSquare() const;

        public:
            void setSamplesPerPixel(int count);

        public:
            double getPixelSamplesScale() const;
            int getSamplesPerPixel() const;
            int getMaxDepth() const;

        private:
            Vector3 _origin;
            float _fov;
            int _samplesPerPixel;
            int _maxDepth;
            double _pixelSamplesScale;
            Vector3 _pixel00Loc;
            Vector3 _pixelDeltaU;
            Vector3 _pixelDeltaV;
    };
}
