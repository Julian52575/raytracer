<h1>Raytracer</h1>
<h2>EPitech Project 2nd year</h2>
<h3>Configuration file format</h3>

Here is a complete example of a complete configuration file:    
```
#Enable concurent computing using your machine's thread
concurent = true;

# Configuration of the camera (optional, will use default value if missing)
camera:    
 {    
    position = {x = 0.0; y = 0.0; z = 1100.0 };    
    rotation = {x = 0.0; y = 0.0; z = 0.0 };    
    fieldOfView = 30.0;    
    focalLength = 50.0;    
    maxDepth = 60;    
    noiseReduction = 400;    
    viewportHeight = 2.0;    
}    
scene :    
{    
    #Optional as well
    sceneName = "fixingCameraPosition";    
    atmosphereTopColor = { r = 0.75; g = 0.83; b = 0.97 };    
    atmosphereBottomColor = { r = 1.0; g = 1.0; b = 1.0; };    
    lightIntensity = 0.7;    
    resolution = { width = 2100; height = 1312; };

    # Obligatory material listing for future object creation
    material = (
        #  Every material needs an id, a color and a type. Light emission and color are optional.
        #{ id = "demo"; color = {r = 1.0; g = 0.0; b = 0.0; }; type = "lambertian"; lightEmission = 0.8; lightColor = {r = 1.0; g = 0.0; b = 0.0} };  

        { id = "GrayMirror"; color = {r = 0.8; g = 0.8; b = 0.8; }; type = "metal"; reflectionStrength = 0.9 },    
        { id = "Normal"; color = { r = 0.3; g = 0.3; b = 0.5; }; type = "lambertian" },    
        { id = "Ground"; color = { r = 0.8; g = 0.8; b = 0.0; }; type = "lambertian" },    
        { id = "Light"; color = { r = 1.0; g = 1.0; b = 1.0; }; type = "lambertian"; lightEmission = 1.0; lightColor = {r = 1.0; g = 1.0; b = 1.0; }; },    
        { id = "Glass"; type = "dielectric"; refraction = 1; }    
    );    

    #  List of primitive objects to render
    primitive = (
        #  Every primitive must have a type, a position and a previously-defined material to use.  
        #{ type = "sphere"; radius = 25.0; position = {x = 60.0; y = 5.0; z = 40.0; }; material = "test" },    
    
        { type = "sphere"; position = {x = 0.0; y = 0.0; z = -150.0; };  radius = 60.0; material = "GrayMirror" } ,    
        { type = "sphere"; position = {x = -120.0; y = 0.0; z = -150.0; };  radius = 60.0; material = "Normal" } ,    
        { type = "sphere"; position = {x = 0.0; y = 230.0; z = -150.0; };  radius = 40.0; material = "Light" } ,    
        { type = "sphere"; position = {x = 120.0; y = 0.0; z = -150.0; };  radius = 60.0; material = "Normal" } ,    
        { type = "sphere"; position = {x = -350.0; y = 0.0; z = -150.0; };  radius = 90.0; material = "GrayMirror" } ,    
        { type = "sphere"; position = {x = 350.0; y = 0.0; z = -150.0; };  radius = 90.0; material = "GrayMirror" } ,    
        { type = "sphere"; position = {x = 0.0; y = -630.0; z = -650.0; };  radius = 800.0; material = "Ground" } ,    
        { type = "sphere"; position = {x = -240.0; y = 0.0; z = -50.0; };  radius = 60.0; material = "Glass" }    
    );    
};
```

If you want to see the progress of the rendering, enable the --verbose option as such:
```
julian$ ./raytracer --verbose scenes/config/default.cfg
Rendering scene using 7 threads. (1 thread was left free for user usage).
Rendered 2067433/2073600        ~99% done.      Rendering complete!
Saved result to Default.ppm.
```

Happy raytracing !
