#include "gui_main.hpp"
#include <stdexcept>
#include "src/main/Core/engine.hpp"
#include "src/main/State/state.hpp"

int MainImGUI::GUIMain(const WorldState &WS, Engine &engine)
{
    if (!glfwInit())
        throw std::runtime_error("GLFW init failed");
    GLFWwindow *window = glfwCreateWindow(1280, 720, "ImGui Simulation Control", NULL, NULL);
    if (!window)
    {
        glfwTerminate();
        throw std::runtime_error("cannot open a window");
    }
    glfwMakeContextCurrent(window);
    gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    std::string error;

    // 4. 메인 엔진 루프
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // UI Design Code
        {
            // Create a window called "Tactical Control Panel" and append into it.
            ImGui::Begin("SimulAI Panel");

            ImGui::Text("Turn %d (%s)", WS.turn, WS.time_unit.c_str());
            if (error.empty())
            {
                if (ImGui::Button("Next Turn"))
                {
                    try { engine.RunTurn(); }
                    catch (const std::exception &e) { error = e.what(); }
                }
            }
            else
            {
                ImGui::TextWrapped("%s", error.c_str());
            }

            GUIWorldStateTree(WS);

            ImGui::End();
        }

        // Rendering
        ImGui::Render();

        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // Set BackGround
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // 5. Free Memory
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}