// This code is in the public domain
// Miguel Rodriguez Gallego

#include "Debug_Panel.hpp"

#include <algorithm>

#include <gtc/type_ptr.hpp>                 // value_ptr

#include <imgui.h>
#include <imgui_impl_opengl3.h>
#include <imgui_impl_sdl2.h>

#include "Scene.hpp"
#include "Window.hpp"

namespace udit
{

    Debug_Panel::Debug_Panel(const Window & window)
    {
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGui::StyleColorsDark();

        ImGui::GetIO().IniFilename = nullptr;       // Don't write imgui.ini to the working directory

        ImGui_ImplSDL2_InitForOpenGL(window.get_handle(), window.get_context());
        ImGui_ImplOpenGL3_Init("#version 330");
    }

    Debug_Panel::~Debug_Panel()
    {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplSDL2_Shutdown();
        ImGui::DestroyContext();
    }

    void Debug_Panel::set_mouse_captured(bool captured)
    {
        mouse_captured = captured;

        // NoMouseCursorChange stops the backend from showing the cursor hidden by SDL
        const ImGuiConfigFlags no_input = ImGuiConfigFlags_NoMouse
                                        | ImGuiConfigFlags_NoMouseCursorChange
                                        | ImGuiConfigFlags_NoKeyboard;

        ImGuiIO & io = ImGui::GetIO();

        if (captured) io.ConfigFlags |=  no_input;
        else          io.ConfigFlags &= ~no_input;
    }

    void Debug_Panel::process_event(const SDL_Event & event)
    {
        // Mouse input belongs to the camera while it is captured. Button releases still go
        // through, so a drag that was in progress when it was captured can end:
        const bool is_mouse_input = event.type == SDL_MOUSEMOTION
                                 || event.type == SDL_MOUSEBUTTONDOWN
                                 || event.type == SDL_MOUSEWHEEL;

        if (mouse_captured && is_mouse_input) return;

        ImGui_ImplSDL2_ProcessEvent(&event);
    }

    bool Debug_Panel::is_typing() const
    {
        return ImGui::GetIO().WantTextInput;
    }

    void Debug_Panel::render(Scene & scene)
    {
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplSDL2_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(10.f, 10.f), ImGuiCond_FirstUseEver);

        if (ImGui::Begin("Scene settings", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
        {
            ImGui::PushItemWidth(200.f);

            draw_performance();
            draw_light(scene);
            draw_fog(scene);

            ImGui::PopItemWidth();
        }
        ImGui::End();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    void Debug_Panel::draw_performance()
    {
        const float fps = ImGui::GetIO().Framerate;     // Average of the last frames

        ImGui::Text("%.0f FPS (%.2f ms)", fps, fps > 0.f ? 1000.f / fps : 0.f);
        ImGui::TextDisabled(mouse_captured ? "Esc: release the mouse" : "Esc: back to the camera");
    }

    void Debug_Panel::draw_light(Scene & scene)
    {
        Light_Settings & light = scene.settings.light;

        ImGui::SeparatorText("Light");
        ImGui::PushID("light");

        ImGui::DragFloat3 ("Position" , glm::value_ptr(light.position), 0.1f, 0.f, 0.f, "%.1f");
        ImGui::ColorEdit3 ("Color"    , glm::value_ptr(light.color));
        ImGui::SliderFloat("Ambient"  , &light.ambient_intensity , 0.f, 1.f, "%.2f");
        ImGui::SliderFloat("Diffuse"  , &light.diffuse_intensity , 0.f, 2.f, "%.2f");
        ImGui::SliderFloat("Specular" , &light.specular_intensity, 0.f, 2.f, "%.2f");
        ImGui::SliderFloat("Shininess", &scene.settings.material.shininess, 1.f, 256.f, "%.0f",
                           ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_AlwaysClamp);

        ImGui::PopID();
    }

    void Debug_Panel::draw_fog(Scene & scene)
    {
        Fog_Settings & fog = scene.settings.fog;

        ImGui::SeparatorText("Fog");
        ImGui::PushID("fog");

        ImGui::DragFloatRange2("Range", &fog.start, &fog.end, 0.25f, 0.f, 200.f, "%.1f", "%.1f",
                               ImGuiSliderFlags_AlwaysClamp);
        ImGui::ColorEdit3("Color", glm::value_ptr(fog.color));

        // The shader divides by (end - start):
        fog.end = std::max(fog.end, fog.start + 0.1f);

        ImGui::PopID();
    }

}
