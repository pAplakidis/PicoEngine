#include "ImGuiLayer.h"

#include "Application.h"

#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>

namespace PicoEngine
{

  ImGuiLayer::ImGuiLayer()
      : Layer("ImGuiLayer")
  {
  }

  void ImGuiLayer::OnAttach()
  {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO &io = ImGui::GetIO();

    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

    auto *window = static_cast<GLFWwindow *>(
        Application::Get().GetWindow().GetNativeWindow());

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 450 core");

    ImGui::StyleColorsDark();

    ImGuiStyle &style = ImGui::GetStyle();

    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
      style.WindowRounding = 0.0f;
      style.Colors[ImGuiCol_WindowBg].w = 1.0f;
    }
  }

  void ImGuiLayer::OnDetach()
  {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
  }

  void ImGuiLayer::Begin()
  {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
  }

  void ImGuiLayer::End()
  {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    ImGuiIO &io = ImGui::GetIO();

    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
    {
      // Save PicoEngine's current OpenGL context
      GLFWwindow *backupContext = glfwGetCurrentContext();

      // Create/update additional native windows
      ImGui::UpdatePlatformWindows();

      // Render detached ImGui windows
      ImGui::RenderPlatformWindowsDefault();

      // Restore PicoEngine's OpenGL context
      glfwMakeContextCurrent(backupContext);
    }
  }

  void ImGuiLayer::OnEvent(Event &event)
  {
    if (!m_BlockEvents)
      return;

    ImGuiIO &io = ImGui::GetIO();

    if (event.IsInCategory(EventCategoryMouse) && io.WantCaptureMouse)
      event.SetHandled(true);

    if (event.IsInCategory(EventCategoryKeyboard) && io.WantCaptureKeyboard)
      event.SetHandled(true);
  }

}
