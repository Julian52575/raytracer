/*
** EPITECH PROJECT, 2024
** raytracer
** File description:
** image_t
*/
#include "../src/image/image.hpp"
#include <assert.h>

using Color = RayTracer::Vector3;

int main(void)
{
    RayTracer::Image *img = new RayTracer::Image(20, 25);
    Color tmp = {15, 987, 7};
    Color tmp2 = {1, 1, 1};
    Color black_m = {0, 0, 0};

    assert(img != nullptr);
    assert(img->getWidth() == 20);
    assert(img->getHeight() == 25);

    img->setPixelColor(0, 1, tmp);
    tmp2 = img->getPixelColor(0, 1);
    assert(tmp == tmp2);

    tmp = img->getPixelColor(0, 2);
    assert(tmp == black_m);
    img->saveToFile("tests_run");
    delete img;
}