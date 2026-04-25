/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/
#include <cstring>
#include "src/raytracer.hpp"
#include "src/parsing/Parsing.hpp"

int main(int argc, char **argv)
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
