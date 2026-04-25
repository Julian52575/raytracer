/*
** EPITECH PROJECT, 2024
** OOP-raytracer
** File description:
** Material list
*/
#pragma once
#include "../IMaterial.hpp"
#include <memory>
#include <vector>


namespace RayTracer {
    
    class MaterialList {
        public:
            MaterialList() = default;
            ~MaterialList() = default;
            void dump(std::ostream& os);

            void
                addMaterial(const std::string& name, std::shared_ptr<IMaterial>& material);
            std::shared_ptr<IMaterial>
                getMaterial(const std::string& name);

        private:
            std::vector<std::pair<std::string, std::shared_ptr<IMaterial>>> _list;
    };

}