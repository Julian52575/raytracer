/*
** EPITECH PROJECT, 2024
** RayTracer
** File description:
** RayTracer
*/

#include "scene.hpp"

namespace RayTracer {

    Scene::Scene()
    {
        this->_objects_list = std::make_shared<ObjectList>();
        this->_plugin_list = std::make_shared<PluginList>();

        SceneConfiguration def;
        this->setConfiguration(def);
    }

    Scene::Scene(SceneConfiguration sceneConfig)
    {
        this->_objects_list = std::make_shared<ObjectList>();
        this->_plugin_list = std::make_shared<PluginList>();

        this->setConfiguration(sceneConfig);
    }

    Scene::~Scene()
    {
    }

    void
    Scene::setConfiguration(SceneConfiguration sceneConfig)
    {
        CameraConfiguration& camConfig = sceneConfig.getCameraConfiguration();
    
        this->_camera = std::make_shared<Camera>(camConfig);
        this->_atmosphereColorTop = sceneConfig.getAtmosphereTopColor();
        this->_atmosphereColorBottom = sceneConfig.getAtmosphereBottomColor();
        this->_atmosphereLightIntensity = sceneConfig.getAtmosphereLightIntensity();
        this->_threading = sceneConfig.getThreadingState();

        this->_image = std::make_shared<Image>(camConfig.getResolutionX(), camConfig.getResolutionY());
        this->_objects_list = sceneConfig.getObjectList();
        this->_sceneName = sceneConfig.getSceneName();
    }


    double Scene::linearToGamma(double linearComponent)
    {
        if (linearComponent > 0)
            return sqrt(linearComponent);

        return 0;
    }

    void Scene::renderColor(int x, int y, const Color &pixelColor)
    {
        static const Interval intensity(0.000, 0.999);

        auto r = linearToGamma(pixelColor.x);
        auto b = linearToGamma(pixelColor.z);
        auto g = linearToGamma(pixelColor.y);

        int rbyte = int(256 * intensity.clamp(r));
        int gbyte = int(256 * intensity.clamp(g));
        int bbyte = int(256 * intensity.clamp(b));

        try {
            this->_image->setPixelColor(x, y, Color(rbyte, gbyte, bbyte));
        } catch (std::exception& ex) {
            this->_image->saveToFile(this->_sceneName);
            throw ex;
        }
    }

    bool Scene::hits(Ray &ray, Interval ray_t, HitRecord &record)
    {
        HitRecord tmpRecord;
        bool hitAnything = false;
        auto closest = ray_t.max;

        for (const auto &object : this->_objects_list->getObjectVector()) {
            if (object->hits(ray, Interval(ray_t.min, closest), tmpRecord)) {
                hitAnything = true;
                closest = tmpRecord.t;
                record = tmpRecord;
            }
        }

        return hitAnything;
    }

    void
    Scene::renderFromTo(std::size_t beginX, std::size_t beginY, std::size_t endX, std::size_t endY)
    {
        for (std::size_t y = beginY; y < endY; y++) {
            for (std::size_t x = beginX; x < endX; x++) {
                Color pixelColor;
                Color averageIncomingLight;


                for (int sample = 0; sample < this->_camera->getSamplesPerPixel(); sample++) {
                    Ray ray = this->_camera->projectRay(x, y);
                    Color incomingLight;

                    pixelColor += rayColor(ray, this->_camera->getMaxDepth(), incomingLight);
                    averageIncomingLight += incomingLight;
                }

                double pixelSamplesScale = this->_camera->getPixelSamplesScale();
                pixelColor *= pixelSamplesScale;

                renderColor(x, y, pixelColor * (averageIncomingLight / this->_camera->getSamplesPerPixel() ));
            }
        }
        return;
    }

    void Scene::render(bool verbose)
    {
        std::size_t width = this->_image->getWidth();
        std::size_t height = this->_image->getHeight();
        std::size_t beginY = 0;
        std::size_t endY = 0;

        if (this->_threading == true && height > 100 && width > 100) {
            //  Image is big enough to multi thread
            try {
                unsigned int threadAvailable = std::thread::hardware_concurrency() - 1;
                if (threadAvailable <= 2)
                    throw NotEnoughThreadException();
                if (verbose == true)
                    std::cout << "Rendering scene using " << threadAvailable << " threads. (1 thread was left free for user usage)." << std::endl;
                
                std::size_t shareY = height / threadAvailable;
                for (unsigned int n = 1; n <= threadAvailable; n++) {
                    beginY = shareY * (n - 1);
                    endY = shareY * n;

                    std::thread *newThread = new std::thread(std::bind(&Scene::renderFromTo, this, 0, beginY, width, endY));
                    this->_threadList.push_back(newThread);
                }

                for (auto& currentThread : this->_threadList) {
                    if (verbose == true) {
                        this->printCompletion();
                        usleep(1500000);
                        std::cout << "." << std::flush;
                        usleep(1500000);
                    }
                    currentThread->join();
                }
                //correction for possible lost due to divising
                this->renderFromTo(0, shareY * threadAvailable, width, height);

                for (auto& thread : this->_threadList) {
                    if (thread != nullptr)
                        delete thread;
                }

            } catch (const std::exception& e) {
                std::cerr << "Caught exception:\t\"" << e.what() << "\" when initializing multithreading, continuing on single thread." << std::endl;
                this->renderFromTo(0, 0, width, height);
            }
        } else {
            std::size_t divider = 25;
            std::size_t shareY = height / divider;
            for (std::size_t n = 1; n <= divider; n++) {
                if (verbose == true)
                    this->printCompletion();
                beginY = shareY * (n - 1);
                endY = shareY * n;
                this->renderFromTo(0, beginY, width, endY);
            }
        }
        if (verbose == true)
            std::cout << "\tRendering complete!" << std::endl;
        this->_image->saveToFile(this->_sceneName);
    }

    Color Scene::rayColor(Ray &ray, int depth, Color &incomingLight)
    {
        if (depth <= 0)
            return Color(0, 0, 0);

        HitRecord record;

        if (this->hits(ray, Interval(0.001f, std::numeric_limits<double>().infinity()), record)) {
            Ray scattered;
            Color attenuation;

            if (record.material->scatter(ray, record, attenuation, scattered)) {
                Color color = rayColor(scattered, depth - 1, incomingLight);
                Color emittedLight = record.material->getEmissionColor() * record.material->getEmissionIntensity();
                incomingLight += emittedLight * color;

                return attenuation * color;
            }

            return Color(0, 0, 0);
        }

        Vector3 unitDirection = Vector3::unitVector(ray.direction);
        double a = 0.5f * (unitDirection.y + 1.0f);
        Color skyColor = this->_atmosphereColorBottom * (1.0f - a) + this->_atmosphereColorTop * a;

        incomingLight += skyColor * this->_atmosphereLightIntensity;

        return skyColor;
    }

    void
    Scene::printCompletion(void)
    {
        std::size_t currentCompletion = this->_image->getCompletion();
        std::size_t everything = this->_image->getHeight() * this->_image->getWidth();

        std::cout << "\r";
        std::cout << "\033[2K";
        std::cout << "Rendered " << currentCompletion << "/" << everything << "\t";
        
        if (currentCompletion == 0) {
            std::cout << std::flush;
            return;
        }
        std::size_t percent = (currentCompletion * 100) / everything;
        std::cout << "~" << percent << "% done";
        std::cout << std::flush;
        this->_lastCompletion = currentCompletion;
    }

    bool
    Scene::threadFinished(void) const
    {
        int i = 0;
    
        for (auto& thread : this->_threadList) {
            if (thread->joinable() == true) {
                return false;
            } else {
                thread->join();
            }
            i++;
        }
        return true;
    }

    bool
    Scene::isImageComplete(void) const
    {
        return this->_image->isComplete();
    }
}
