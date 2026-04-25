/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "camera.hpp"

namespace RayTracer {

    Camera::Camera()
    {
        CameraConfiguration def;
        this->setConfiguration(def);
    }

    Camera::Camera(const CameraConfiguration& config)
    {
        this->setConfiguration(config);
    }

    void
    Camera::setConfiguration(const CameraConfiguration& config)
    {
        this->_origin = config.getOrigin();
        this->_fov = config.getFov();
        this->_maxDepth = config.getMaxDepth();
        this->setSamplesPerPixel(config.getSamplesPerPixel());

        float theta = this->_fov * (M_PI / 180.0f);
        float h = tan(theta / 2);

        float viewportHeight = config.getViewportHeight();
        viewportHeight *= h * config.getFocalLength();

        float viewportWidth = viewportHeight * (double(config.getResolutionX()) / config.getResolutionY());
        Vector3 lookAt(this->_origin.x, this->_origin.y, this->_origin.z - config.getFocalLength());
        Vector3 w = Vector3::unitVector(this->_origin - lookAt);
        Vector3 vup(0, 1, 0);
        Vector3 u = Vector3::unitVector(Vector3::cross(vup, w));
        Vector3 v = Vector3::cross(w, u);
        Vector3 viewportU = u * viewportWidth;
        Vector3 viewportV = (v * -1) * viewportHeight;

        this->_pixelDeltaU = viewportU / (double) config.getResolutionX();
        this->_pixelDeltaV = viewportV / (double) config.getResolutionY();

        Vector3 viewportUpperLeft = this->_origin - (w * config.getFocalLength()) - viewportU / 2 - viewportV / 2;

        this->_pixel00Loc = viewportUpperLeft + ((_pixelDeltaU + _pixelDeltaV) * 0.5);
    }

    Ray Camera::projectRay(int x, int y) const
    {
        Vector3 offset = sampleSquare();
        Vector3 pixelDeltaU = this->_pixelDeltaU;
        Vector3 pixelDeltaV = this->_pixelDeltaV;
        Vector3 pixel00Loc = this->_pixel00Loc;

        Vector3 pixelSample = pixel00Loc
            + (pixelDeltaU * (x + offset.x))
            + (pixelDeltaV * (y + offset.y));

        Vector3 rayOrigin = this->_origin;
        Vector3 rayDirection = pixelSample - rayOrigin;

        return Ray(rayOrigin, rayDirection);
    }

    void Camera::setSamplesPerPixel(int count)
    {
        this->_samplesPerPixel = count;
        this->_pixelSamplesScale = 1.0f / this->_samplesPerPixel;
    }

    Vector3 Camera::sampleSquare() const
    {
        return Vector3(
            randomDouble() - 0.5f,
            randomDouble() - 0.5f,
            0
        );
    }

    double Camera::getPixelSamplesScale() const
    {
        return this->_pixelSamplesScale;
    }

    int Camera::getSamplesPerPixel() const
    {
        return this->_samplesPerPixel;
    }

    int Camera::getMaxDepth() const
    {
        return this->_maxDepth;
    }
}
