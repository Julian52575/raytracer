/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** image
*/

#ifndef IMAGE_HPP_
    #define IMAGE_HPP_
    #include "../vector3/vector3.hpp"
    #include <array>
    #include <iomanip>
    #include <fstream>
    #include <exception>

namespace RayTracer {
    using Color = Vector3;

    class OutOfBoundPixelRequestException : std::exception {
        public:
            const char *what() { return "An out of bound pixel was requested."; };
    };
    class OutputFileException : public std::exception {
        public:
            const char *what() { return "An error occured with the provided output path."; };
    };

/**
 * @ingroup World
 * @brief Holds the full generated image
 * @class Image
 */
    class Image {
        public:
            Image(const std::size_t width, const std::size_t height);
            ~Image();
        public:
            void
                setPixelColor(const std::size_t x, const std::size_t y, const Color color);
        public:
            std::size_t
                getWidth(void) const;
            std::size_t
                getHeight(void) const;
            Color
                getPixelColor(const std::size_t x, const std::size_t y) const;
            std::size_t
                getCompletion(void) const;
            bool
                isComplete(void) const;
        public:
            void
                saveToFile(const std::string& path);
            void
                saveToFile(std::ofstream& stream);

        private:
            std::size_t _width = 0;
            std::size_t _height = 0;
            std::pair<Color, bool>** _image;
            std::size_t _count = 0;

        private:
            bool
                checkInBound(const std::size_t x, const std::size_t y) const;


    }; //class

}

#endif /* !IMAGE_HPP_ */
