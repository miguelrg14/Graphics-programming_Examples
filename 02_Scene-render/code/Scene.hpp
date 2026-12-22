
// This code is in the public domain
// Miguel Rodriguez Gallego

#pragma once

#include <memory>
#include <string>
#include <glad/glad.h>
#include <glm.hpp>
#include "Color.hpp"
#include "Color_Buffer.hpp"
#include "Camera.hpp"
#include "Skybox.hpp"
#include "Cube.hpp"
#include "Terrain.hpp"

#include "SceneNode.hpp"
#include "Scene_Settings.hpp"

namespace udit
{

    class Scene
    {
    private:

        std::unique_ptr<SceneNode> rootNode;           // Opaque objects
        std::unique_ptr<SceneNode> transparentRoot;    // Drawn last, with blending

        // Post-processing: off-screen framebuffer resolution
        static constexpr GLsizei low_resolution_size = 256;

        GLsizei  framebuffer_width = low_resolution_size;
        GLsizei framebuffer_height = low_resolution_size;

        bool  low_resolution      = true;     // R key: 256x256 retro look or native resolution
        bool  post_effect_enabled = true;     // P key: sepia filter on/off

        static const std::string           vertex_shader_code;
        static const std::string         fragment_shader_code;
        static const std::string    effect_vertex_shader_code;
        static const std::string  effect_fragment_shader_code;
        static const std::string   terrain_vertex_shader_code;
        static const std::string terrain_fragment_shader_code;
        static const std::string         texture_path_terrain;

        /// Shader programs
        GLuint          program_id = 0;
        GLuint   effect_program_id = 0;
        GLuint  terrain_program_id = 0;

        /// Uniform locations
        GLint           model_view_matrix_id = -1;
        GLint           projection_matrix_id = -1;
        GLint               normal_matrix_id = -1;
        GLint              light_position_id = -1;
        GLint                 light_color_id = -1;
        GLint           ambient_intensity_id = -1;
        GLint           diffuse_intensity_id = -1;
        GLint          specular_intensity_id = -1;
        GLint              material_color_id = -1;
        GLint              specular_color_id = -1;
        GLint                   shininess_id = -1;
        GLint                    fog_near_id = -1;
        GLint                     fog_far_id = -1;
        GLint                   fog_color_id = -1;
        GLint              effect_enabled_id = -1;
        GLint   terrain_projection_matrix_id = -1;
        GLint   terrain_model_view_matrix_id = -1;

        /// Terrain (height-mapped grid)
        GLuint height_texture_id = 0;
        Terrain terrain;

        /// Animated cubes, drawn through the scene graph. The nodes are owned by the
        /// graph; these pointers are only kept to update their transforms.
        std::shared_ptr<Cube> cube_mesh;
        GLuint      cube_texture_id  = 0;
        SceneNode * spinning_cube    = nullptr;
        SceneNode * orbiting_cube    = nullptr;        // Child of spinning_cube
        SceneNode * transparent_cube = nullptr;

        float angle;

        /// Post-processing
        GLuint           framebuffer_id = 0;
        GLuint           depthbuffer_id = 0;
        GLuint           out_texture_id = 0;
        GLuint     framebuffer_quad_vao = 0;
        GLuint framebuffer_quad_vbos[2] = { 0, 0 };

        int window_width  = 0;
        int window_height = 0;

    public:

        /// Camera
        Camera camera;
        Skybox skybox;

        /// Light, material and fog values, uploaded every frame
        Scene_Settings settings;

        Scene(unsigned width, unsigned height);
        ~Scene();

        Scene(const Scene &) = delete;
        Scene & operator = (const Scene &) = delete;

        void   update(float delta_time);
        void   render();
        void   resize(unsigned width, unsigned height);

        /// Runtime post-processing controls
        void   toggle_post_effect();
        void   toggle_low_resolution();

    private:

        /// Post-processing
        void   build_framebuffer();
        void   resize_framebuffer(GLsizei width, GLsizei height);

        void load_mesh
        (
            const std::string& mesh_file_path, 
            const std::string& texture_file_path, 
            const glm::mat4& localTransform = glm::mat4(1.0f)
        );

        /// These upload the current settings. The main program must be in use:
        void   upload_light(const glm::mat4 & view);
        void   upload_material();
        void   upload_fog();
    };
}