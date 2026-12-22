// This code is in the public domain
// Miguel Rodriguez Gallego

#pragma once

#include <glm.hpp>

namespace udit
{

    /// Point light fixed in world space, above and to the side of the scene
    struct Light_Settings
    {
        glm::vec3 position           { 10.f, 20.f, 10.f };
        glm::vec3 color              {  1.f,  1.f,  1.f };
        float     ambient_intensity  = 0.2f;
        float     diffuse_intensity  = 0.8f;
        float     specular_intensity = 1.f;             // Highlight strength
    };

    /// Surface shared by every object drawn with the main program
    struct Material_Settings
    {
        glm::vec3 color              { 1.f, 1.f, 1.f };
        glm::vec3 specular_color     { 1.f, 1.f, 1.f }; // Highlight colour
        float     shininess          = 32.f;
    };

    /// Linear distance fog
    struct Fog_Settings
    {
        float     start              = 30.f;            // Where the fog starts
        float     end                = 50.f;            // Where the fog is complete
        glm::vec3 color              { 0.8f, 0.8f, 0.9f };
    };

    /// Values that can change while the program runs. Scene uploads them every frame.
    struct Scene_Settings
    {
        Light_Settings    light;
        Material_Settings material;
        Fog_Settings      fog;
    };

}
