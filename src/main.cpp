/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/
#include "raytracer.hpp"
#include <string.h>

/**
* @brief the main.
* @file main.cpp.
*/
int main(const int argc, char * const *argv)
{
    if (argc == 1) {
        RayTracer::print_usage();
        return 84;
    }
    if ((strcmp(argv[1], "--help") == 0)
    || strcmp(argv[1], "-h") == 0) {
        RayTracer::print_usage();
        return 0;
    }
    RayTracer::RayTracerConfiguration config(argc, argv);
    RayTracer::RayTracer rt = RayTracer::RayTracer(config);
    rt.run();
    return 0;
}
