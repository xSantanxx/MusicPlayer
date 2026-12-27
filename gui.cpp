#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include "Player.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

int main() {
    if (!glfwInit()) return 1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Music Player", nullptr, nullptr);
    if (!window) return 1;

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 150");

    Player player;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::Begin("Controls");
        if (ImGui::Button("Play")) player.play();
        ImGui::SameLine();
        if (ImGui::Button("Pause")) player.pause();
        ImGui::SameLine();
        if (ImGui::Button("Next")) player.next();
        ImGui::SameLine();
        if (ImGui::Button("Previous")) player.previous();
        ImGui::SameLine();
        if (ImGui::Button("Restart")) player.restart();
        ImGui::SameLine();
        if (ImGui::Button("Loud")) player.loud();
        ImGui::SameLine();
        if (ImGui::Button("Quiet")) player.quiet();
        ImGui::SameLine();
        if (ImGui::Button("Default Volume")) player.defaultVolume();
        ImGui::SameLine();
        if (ImGui::Button("Decode")) player.decode();
        ImGui::SameLine();
        if (ImGui::Button("Stream")) player.stream();
        ImGui::SameLine();
        if (ImGui::Button("Quit")) glfwSetWindowShouldClose(window, GLFW_TRUE);
        ImGui::SameLine();
        ImGui::End();

        ImGui::Render();
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}