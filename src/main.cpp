#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <GLFW/glfw3.h>

#include <cstdio>
#include <cstring>

static bool g_show_demo_window = false;

static void *SettingsReadOpen(ImGuiContext *, ImGuiSettingsHandler *, const char *name)
{
    return strcmp(name, "App") == 0 ? (void *)1 : nullptr;
}

static void SettingsReadLine(ImGuiContext *, ImGuiSettingsHandler *, void *, const char *line)
{
    int val;
    if (sscanf(line, "ShowDemoWindow=%d", &val) == 1)
        g_show_demo_window = val != 0;
}

static void SettingsWriteAll(ImGuiContext *, ImGuiSettingsHandler *handler, ImGuiTextBuffer *buf)
{
    buf->appendf("[%s][App]\n", handler->TypeName);
    buf->appendf("ShowDemoWindow=%d\n", g_show_demo_window);
}

static void glfw_error_callback(int error, const char *description)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

int main(int, char **)
{
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit())
        return 1;

    const char *glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    GLFWwindow *window = glfwCreateWindow(1280, 720, "ImGui App", nullptr, nullptr);
    if (!window)
        return 1;

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGuiSettingsHandler app_handler;
    app_handler.TypeName = "App";
    app_handler.TypeHash = ImHashStr("App");
    app_handler.ReadOpenFn = SettingsReadOpen;
    app_handler.ReadLineFn = SettingsReadLine;
    app_handler.WriteAllFn = SettingsWriteAll;
    ImGui::AddSettingsHandler(&app_handler);

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    ImVec4 clear_color = ImVec4(0.45f, 0.55f, 0.60f, 1.00f);

    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiMod_Shift | ImGuiKey_I, ImGuiInputFlags_RouteGlobal))
            g_show_demo_window = !g_show_demo_window;
        if (ImGui::Shortcut(ImGuiMod_Ctrl | ImGuiKey_Q, ImGuiInputFlags_RouteGlobal))
            glfwSetWindowShouldClose(window, true);

        if (ImGui::BeginMainMenuBar())
        {
            if (ImGui::BeginMenu("File"))
            {
                if (ImGui::MenuItem("Exit", "Ctrl+Q"))
                    glfwSetWindowShouldClose(window, true);
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("View"))
            {
                ImGui::MenuItem("Demo Window", "Ctrl+Shift+I", &g_show_demo_window);
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

        ImGui::Begin("Hello, world!");
        ImGui::Text("This is a Dear ImGui docking project template.");
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)",
                    1000.0 / io.Framerate, io.Framerate);
        ImGui::End();

        if (g_show_demo_window)
            ImGui::ShowDemoWindow(&g_show_demo_window);

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(clear_color.x, clear_color.y, clear_color.z, clear_color.w);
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
