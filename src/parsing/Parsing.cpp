/*
** EPITECH PROJECT, 2024
** OOP-raytracer
** File description:
** Parsing
*/

#include "Parsing.hpp"

namespace RayTracer {

    void Parsing::dump(std::ostream& os)
    {
        os << "Dumping Parsing:\n";
        this->_materialList->dump(os);
        this->_sceneConfig.dump(std::cout);
        os << "End of dump." << std::endl;
    }

    Parsing::Parsing(const std::string& filename)
    {
        try
        {
            this->_config.readFile(filename.c_str());
        }
        catch (const libconfig::FileIOException &fioex)
        {
            std::cerr << "Error: File IO error while reading file." << std::endl;
            throw fioex;
        }
        catch (const libconfig::ParseException &pex)
        {
            std::cerr << "Error: Parse error at " << pex.getFile() << ":" << pex.getLine() << " - " << pex.getError() << std::endl;
            throw pex;
        }
        this->_materialList = std::make_unique<MaterialList>();
        this->_objectList = std::make_unique<ObjectList>();
        this->_pluginList = std::make_unique<PluginList>();

        this->parseCamera();
        this->parseScene();
    }

    Parsing::~Parsing()
    {
    }

    const SceneConfiguration&
    Parsing::getSceneConfiguration(void) const
    {
        return this->_sceneConfig;
    }

        /*
    void Parsing::loadFromFile(const char *filename)
    {

        // Parse Materials
        libconfig::Setting &Material = cfg.lookup("materials");
        libconfig::Setting &lightSettings = Material.lookup("light");
        for (int i = 0; i < lightSettings.getLength(); ++i)
        {
            libconfig::Setting &sphere = sphereSettings[i];
            Vector3 position;
            double radius = 0;


            sphere.lookupValue("material", position.x);
            sphere.lookupValue("y", position.y);
            sphere.lookupValue("z", position.z);
            sphere.lookupValue("r", radius);
            sphereSettings[i]["color"].lookupValue("r", s.color.r);
            sphereSettings[i]["color"].lookupValue("g", s.color.g);
            sphereSettings[i]["color"].lookupValue("b", s.color.b);
            this->spheres.push_back(s);
        }

        // Parse primitives
        libconfig::Setting &primitives = cfg.lookup("primitives");
        libconfig::Setting &sphereSettings = primitives.lookup("spheres");
        for (int i = 0; i < sphereSettings.getLength(); ++i)
        {
            //Vector3 position, double radius, std::shared_ptr<IMaterial> material
            libconfig::Setting &sphere = sphereSettings[i];
            Vector3 position;
            double radius = 0;


            sphere.lookupValue("x", position.x);
            sphere.lookupValue("y", position.y);
            sphere.lookupValue("z", position.z);
            sphere.lookupValue("r", radius);
            sphereSettings[i]["color"].lookupValue("r", s.color.r);
            sphereSettings[i]["color"].lookupValue("g", s.color.g);
            sphereSettings[i]["color"].lookupValue("b", s.color.b);
            this->spheres.push_back(s);
        }

        libconfig::Setting &planeSettings = primitives.lookup("planes");
        for (int i = 0; i < planeSettings.getLength(); ++i)
        {
            libconfig::Setting &plane = planeSettings[i];
            Plane p;
            std::string axisString;
            plane.lookupValue("axis", axisString);
            p.axis = axisString[0];
            plane.lookupValue("position", p.position);
            planeSettings[i]["color"].lookupValue("r", p.color.r);
            planeSettings[i]["color"].lookupValue("g", p.color.g);
            planeSettings[i]["color"].lookupValue("b", p.color.b);
            this->planes.push_back(p);
        }
    }
        */

    void
    Parsing::parseCamera(void)
    {
        libconfig::Setting& root = this->_config.getRoot();
        if (root.exists("camera") == false) {
            std::cout << "Warning:\tNo \'camera\' section found in the configuration file. Proceding with default values...\n";
            return;
        }

        CameraConfiguration& camConfig = this->_sceneConfig.getCameraConfiguration();
        const libconfig::Setting& camera = root["camera"];
        Vector3 pos = camConfig.getOrigin();
        Vector3 rot = camConfig.getRotation();
        float fov = camConfig.getFov();
        float focalLength = camConfig.getFocalLength();
        float viewportHeight = camConfig.getViewportHeight();
        int maxDepth = camConfig.getMaxDepth();
        int samplesPerPixel = camConfig.getSamplesPerPixel();

        if (camera.exists("position") == true) {
            if (camera["position"].lookupValue("x", pos.x) == true
            && camera["position"].lookupValue("y", pos.y) == true
            && camera["position"].lookupValue("z", pos.z) == true) {
                    camConfig.setOrigin(pos);
            } else {
                std::cerr << "Line " << camera["position"].getSourceLine() << ":\tExpect float values for \'position\'." << std::endl;
                throw InvalidParameterTypeException();
            }
        }

        if (camera.exists("rotation") == true) {
            if (camera["rotation"].lookupValue("x", rot.x) == true
            && camera["rotation"].lookupValue("y", rot.y) == true
            && camera["rotation"].lookupValue("z", rot.z) == true) {
                camConfig.setRotation(rot);
            } else {
                std::cerr << "Line " << camera.getSourceLine() << ":\tExpect float values for \'rotation\'." << std::endl;
                throw InvalidParameterTypeException();
            }
        }
    
        if (camera.exists("fieldOfView") == true) {
            if (camera.lookupValue("fieldOfView", fov) == true)
                camConfig.setFov(fov);
        }

        if (camera.exists("focalLength") == true) {
            if (camera.lookupValue("focalLength", focalLength) == true)
                camConfig.setFocalLength(focalLength);
        }

        if (camera.exists("maxDepth")) {
            if (camera.lookupValue("maxDepth", maxDepth) == true)
                camConfig.setMaxDepth(maxDepth);
        }

        if (camera.exists("noiseReduction")) {
            if (camera.lookupValue("noiseReduction", samplesPerPixel) == true)
                camConfig.setSamplesPerPixel(samplesPerPixel);
        }

        if (camera.exists("viewportHeight")) {
            if (camera.lookupValue("viewportHeight", viewportHeight) == true)
                camConfig.setViewportHeight(viewportHeight);
        }

        this->_sceneConfig.setCameraConfig(camConfig);
    }

    void
    Parsing::parseScene(void)
    {
        libconfig::Setting& root = this->_config.getRoot();
        if (root.exists("scene") == false) {
            std::cerr << "Error:\tNo \'scene\' section was defined." << std::endl;
            throw NoSceneException();
        }

        if (root.exists("concurent") == true) {
            bool threading = false;
            root.lookupValue("concurent", threading);
            this->_sceneConfig.setThreadingState(threading);
        }

        CameraConfiguration& camConfig = this->_sceneConfig.getCameraConfiguration();
        const libconfig::Setting& scene = root["scene"];
        int width = camConfig.getResolutionX();
        int height = camConfig.getResolutionY();
        Color top = this->_sceneConfig.getAtmosphereTopColor();
        Color bottom = this->_sceneConfig.getAtmosphereBottomColor();
        float lightIntensity = this->_sceneConfig.getAtmosphereLightIntensity();

        if (scene.exists("sceneName")) {
            std::string sceneName;
            scene.lookupValue("sceneName", sceneName);
            this->_sceneConfig.setSceneName(sceneName);
        }

        if (scene.exists("resolution")) {
            if (scene["resolution"].lookupValue("width", width) == true)
                camConfig.setResolutionX( (std::size_t) width);
         
            if (scene["resolution"].lookupValue("height",height) == true)
                camConfig.setResolutionY( (std::size_t) height);

        }
        if (scene.exists("atmosphereTopColor")) {
            if (scene["atmosphereTopColor"].lookupValue("r", top.x) == true
            && scene["atmosphereTopColor"].lookupValue("g", top.y) == true
            && scene["atmosphereTopColor"].lookupValue("b", top.z) == true ) {
                this->_sceneConfig.setAtmosphereTopColor(top);
            }
        }

        if (scene.exists("atmosphereBottomColor")) {
            if (scene["atmosphereBottomColor"].lookupValue("r", bottom.x) == true
            && scene["atmosphereBottomColor"].lookupValue("g", bottom.y) == true
            && scene["atmosphereBottomColor"].lookupValue("b", bottom.z) == true ) {
                this->_sceneConfig.setAtmosphereBottomColor(bottom);
            }
        }

        if (scene.exists("lightIntensity")) {
            if (scene.lookupValue("lightIntensity", lightIntensity) == true)
                this->_sceneConfig.setAtmosphereLightIntensity(lightIntensity);
        }

        this->_sceneConfig.setCameraConfig(camConfig);
        this->parseMaterials(scene);
        this->parsePrimitives(scene);
    }

    void
    Parsing::parseMaterials(const libconfig::Setting& root)
    {
        if (root.exists("material") == false) {
            std::cerr << "Error:\tNo \'material\' section was defined inside the \'scene\' section." << std::endl;
            throw NoMaterialException();
        }

        const libconfig::Setting& material = root["material"];
        std::shared_ptr<IMaterial> current;
        std::string materialType;
        std::string materialId;
        Color color;
        int refraction = 0;
        double reflectionStrength = 0.0;
        Color lightColor = {1.0f, 1.0f, 1.0f};
        double lightEmision = 0.0;


        for (int i = 0; i < material.getLength(); i++) {
            if (material[i].exists("id") == false) {
                std::cerr << "Line " << material[i].getSourceLine() << ":\tNo \'id\' provided." << std::endl;
                throw MissingParameterException();
            }
            if (material[i].exists("type") == false) {
                std::cerr << "Line " << material[i].getSourceLine() << ":\tNo material \'type\' provided." << std::endl;
                throw MissingParameterException();
            }
            material[i].lookupValue("type", materialType);
            material[i].lookupValue("id", materialId);
            color = {0, 0, 0};
            refraction = 0;
            reflectionStrength = 0.0;
            lightColor = {1.0f, 1.0f, 1.0f};
            lightEmision = 0.0;

            if (material[i].exists("color") == true) {
                if (material[i]["color"].lookupValue("r", color.x) == false
                ||  material[i]["color"].lookupValue("g", color.y) == false
                ||  material[i]["color"].lookupValue("b", color.z) == false ) {
                    std::cerr << "Line " << material[i]["color"].getSourceLine() << ":\tExpect float values for \'color\'." << std::endl;
                    throw InvalidParameterTypeException();
                }
            } else {
                std::cerr << "Line " << material[i].getSourceLine() << ":\tNo \'color\' provided for material." << std::endl;
                throw MissingParameterException();
            }
            if (material[i].exists("lightColor")) {
                if (material[i]["lightColor"].lookupValue("r", lightColor.x) == false
                || material[i]["lightColor"].lookupValue("g", lightColor.y) == false
                || material[i]["lightColor"].lookupValue("b", lightColor.z) == false) {
                    std::cerr << "Line " << material[i]["lightColor"].getSourceLine() << ":\tExpect float values for \'lightColor\'." << std::endl;
                    throw InvalidParameterTypeException();
                }
            }
            if (material[i].exists("lightEmission")) {
                if (material[i].lookupValue("lightEmission", lightEmision) == false) {
                    std::cerr << "Line " << material[i].getSourceLine() << ":\tExpect float values for \'lightEmission\'." << std::endl;
                    throw InvalidParameterTypeException();
                }
            } //color check


            if (materialType == "dielectric") {
                if (material[i].exists("refraction") == false) {
                    std::cerr << "Line " << material[i].getSourceLine() << ":\tNo \'refraction\' for dielectric." << std::endl;
                    throw MissingParameterException();
                }
                if (material[i].lookupValue("refraction", refraction) == false) {
                    std::cerr << "Line " << material[i].getSourceLine() << ":\tInvalid \'refraction\' specified for dielectric material" << materialType << "." << std::endl;
                    throw MissingParameterException();
                } //refraction check
                current = this->_factory.buildMaterial<Dielectric>(refraction, color);
            } else {
                if (materialType == "metal") {
                    if (material[i].exists("reflectionStrength") == false || material[i].lookupValue("reflectionStrength", reflectionStrength) == false) {
                        std::cerr << "Line " << material[i].getSourceLine() << ":\tNo \'reflectionStrength\' was provided for \'" << materialType << "\'." << std::endl;
                        throw MissingParameterException();
                    }
                    current = this->_factory.buildMaterial<Metal>(color, reflectionStrength);
                } //metal check
                else if (materialType == "lambertian") {
                    current = this->_factory.buildMaterial<Lambertian>(color);
                } //lambertian check
                else {
                    std::cerr << "Line " << material[i].getSourceLine() << ":\tUnknow material type \'" << materialType << "\'." << std::endl;
                    throw UnknowParameterException();
                } //unknow check
            } // dielectric check
            lightColor += lightColor - lightColor;
            if (lightEmision > 0.0f)
                current->setEmission(lightColor, lightEmision);
            this->_materialList->addMaterial(materialId, current);
        } // for loop
    }

    void
    Parsing::parsePrimitives(const libconfig::Setting& root)
    {
        if (root.exists("primitive") == false) {
            std::cerr << "Error:\tNo \'primitive\' section was defined." << std::endl;
            throw NoPrimitiveException();
        }
        
        const libconfig::Setting& primitive = root["primitive"];
        Vector3 pos;
        double radius;
        std::string objectType;
        std::string materialName;
        std::shared_ptr<IMaterial> material;
        std::shared_ptr<IObject> current;

        for (int i = 0; i < primitive.getLength(); i++) {
            if (primitive[i].exists("type") == false) {
                std::cerr << "Line " << primitive[i].getSourceLine() << ":\tNo \'type\' field for object." << std::endl;
                throw MissingParameterException();
            }
            primitive[i].lookupValue("type", objectType);
            if (objectType != "sphere") {
                std::cerr << "Line " << primitive[i].getSourceLine() << ":\tUnknow object type \'" << objectType << "\'." << std::endl;
                throw UnknowParameterException();
            }

            if (primitive[i].exists("position") == false) {
                std::cerr << "Line " << primitive[i].getSourceLine() << ":\tNo \'position\' provided." << std::endl;
                throw MissingParameterException();
            }
            if (primitive[i]["position"].exists("x") == false || primitive[i]["position"].exists("y") == false || primitive[i]["position"].exists("z") == false) {
                std::cerr << "Line " << primitive[i].getSourceLine() << ":\tProvided position is not 3 dimensional." << std::endl;
                throw MissingParameterException();
            }

            if (primitive[i]["position"].lookupValue("x", pos.x) == false
            || primitive[i]["position"].lookupValue("y", pos.y) == false
            || primitive[i]["position"].lookupValue("z", pos.z) == false) {
                std::cerr << "Line " << primitive[i]["position"].getSourceLine() << ":\tExpect float values for \'position\'." << std::endl;
                throw InvalidParameterTypeException();
            }
            if (primitive[i].exists("radius") == false) {
                std::cerr << "Line " << primitive[i].getSourceLine() << ":\tNo \'radius\' provided." << std::endl;
                throw MissingParameterException(); 
            }
            if (primitive[i].lookupValue("radius", radius) == false) {
                std::cerr << "Line " << primitive[i].getSourceLine() << ":\tExpect float values for \'radius\'." << std::endl;
                throw InvalidParameterTypeException();
            }

            if (primitive[i].exists("material") == false) {
                std::cerr << "Line " << primitive[i].getSourceLine() << ":\tNo \'material\' provided." << std::endl;
                throw MissingParameterException(); 
            }
            if (primitive[i].lookupValue("material", materialName) == false) {
                std::cerr << "Line " << primitive[i].getSourceLine() << ":\tNo material provided." << std::endl;
            }
            material = this->_materialList->getMaterial(materialName);
            if (material == nullptr) {
                std::cerr << "Error:\tUndefined material \'" << materialName << "\'." << std::endl;
                throw UnknowParameterException();
            }
            current = this->_factory.buildObject<Sphere>(pos, radius, material);
            this->_objectList->addObject(current);
        } // sphere for loop
        this->_sceneConfig.setObjectList(this->_objectList);
    }
}