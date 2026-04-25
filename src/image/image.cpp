/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** image
*/
#include "image.hpp"

namespace RayTracer {

    Image::Image(const std::size_t width, const std::size_t height) : _width(width), _height(height)
    {
        //this->_image = new Color*[height];
        this->_image = new std::pair<Color, bool>*[height];

        for (std::size_t y = 0; y < height; y++) {
            this->_image[y] = new std::pair<Color, bool>[width];
        }

    }

    Image::~Image()
    {
        for (std::size_t y = 0; y < this->_height; y++) {
            delete [] this->_image[y];
        }
        delete [] this->_image;
    }

    void
    Image::setPixelColor(const std::size_t x, const std::size_t y, const Color color)
    {
        if (this->checkInBound(x, y) == false) {
            std::cerr << "Error:\tPixel (" << x << "x, " << y << "y) is out of bound." << std::endl;
            throw OutOfBoundPixelRequestException();
        }
        
        if (this->_image[y][x].second == false) {
            this->_count += 1;
            this->_image[y][x].second = true;
        }
        this->_image[y][x].first = color;
    }

    Color
    Image::getPixelColor(const std::size_t x, const std::size_t y) const
    {
        if (this->checkInBound(x, y) == false)
            throw OutOfBoundPixelRequestException();
        
        const Color dup = this->_image[y][x].first;
        return dup;
    }

    std::size_t
    Image::getWidth(void) const
    {
        return this->_width;
    }

    std::size_t
    Image::getHeight(void) const
    {
        return this->_height;
    }

    std::size_t
    Image::getCompletion(void) const
    {
        return this->_count;
    }

    void
    Image::saveToFile(const std::string& name)
    {
        std::ofstream file;
        std::string path;

        if (name.empty() == true) {
            auto t = std::time(nullptr);
            auto tm = *std::localtime(&t);
            std::ostringstream oss;
            oss << std::put_time(&tm, "%d-%m-%H%M%S");
            auto date = oss.str();
            path = "result-" + date;
        } else {
            path = name + ".ppm";
        }
        file.open(path, std::ofstream::out | std::ofstream::trunc);
        if (file.good() == false) {
            throw OutputFileException();
        }
        //  Format
        file << "P3\n";
        //  Size
        file << this->_width << " " << this->_height << "\n";
        //  Max Value
        file << "255\n";
        //padding
        file << "\n";
        for (std::size_t y = 0; y < this->_height; y++) {
            for (std::size_t x = 0; x < this->_width; x++) {
                file << (this->_image[y][x].first.x <= 255 ? this->_image[y][x].first.x : 255) << " ";
                file << (this->_image[y][x].first.y <= 255 ? this->_image[y][x].first.y : 255) << " ";
                file << (this->_image[y][x].first.z <= 255 ? this->_image[y][x].first.z : 255) << "\n";
            }
        }
        std::cout << "Saved result to " << path << "." << std::endl;
        file.close();
    }
    void
    Image::saveToFile(std::ofstream& stream)
    {
        //  Format
        stream << "P3\n";
        //  Size
        stream << this->_width << " " << this->_height << "\n";
        //  Max Value
        stream << "255\n";
        //padding
        stream << "\n";
        for (std::size_t y = 0; y < this->_height; y++) {
            for (std::size_t x = 0; x < this->_width; x++) {
                stream << (this->_image[y][x].first.x <= 255 ? this->_image[y][x].first.x : 255) << " ";
                stream << (this->_image[y][x].first.y <= 255 ? this->_image[y][x].first.y : 255) << " ";
                stream << (this->_image[y][x].first.z <= 255 ? this->_image[y][x].first.z : 255) << "\n";
            }
        }
    }

    bool
    Image::isComplete(void) const
    {
        return (this->_count >= this->_width * this->_height);
    }

    bool
    Image::checkInBound(const std::size_t x, const std::size_t y) const
    {
        if (x > this->_width)
            return false;
        if (y > this->_height)
            return false;
        return true;
    }

}