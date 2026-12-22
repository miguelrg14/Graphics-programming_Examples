// This code is in the public domain
// Miguel Rodriguez Gallego

#pragma once

#include <SDL.h>

namespace udit
{

    class Scene;
    class Window;

    /// Dear ImGui panel drawn on top of the scene, used to edit its settings at runtime.
    /// It must be destroyed before the window, because it owns OpenGL resources.
    class Debug_Panel
    {
    private:

        bool mouse_captured = false;

    public:

        explicit Debug_Panel(const Window & window);
        ~Debug_Panel();

        Debug_Panel(const Debug_Panel &) = delete;
        Debug_Panel & operator = (const Debug_Panel &) = delete;

        /// While the camera has the mouse, the panel is visible but ignores input
        void set_mouse_captured(bool captured);

        void process_event(const SDL_Event & event);

        /// True while the user types a value, so the keys are not used as shortcuts too
        bool is_typing() const;

        /// Builds and draws the panel. Call it after Scene::render.
        void render(Scene & scene);

    private:

        void draw_performance();
        void draw_light(Scene & scene);
        void draw_fog(Scene & scene);
    };

}
