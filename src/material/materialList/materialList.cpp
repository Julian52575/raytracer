/*
** EPITECH PROJECT, 2024
** OOP-raytracer
** File description:
** Material list
*/

#include "materialList.hpp"

namespace RayTracer {

    void
    MaterialList::addMaterial(const std::string& name, std::shared_ptr<IMaterial>& material)
    {
        this->_list.push_back({name, material});
    }

    std::shared_ptr<IMaterial>
    MaterialList::getMaterial(const std::string& name)
    {
        for (auto& pair : this->_list) {
            if (pair.first == name)
                return pair.second;
        }
        return nullptr;
    }
    void MaterialList::dump(std::ostream& os)
    {
        os << "Material list of size " << this->_list.size() << ":\n";
        for (auto &obj : this->_list) {
            os << "- Material name:\t" << obj.first << ".\n";
        }
        os << std::endl;
    }
}