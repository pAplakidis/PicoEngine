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
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls

    auto *window = static_cast<GLFWwindow *>(Application::Get().GetWindow().GetNativeWindow());

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 450 core");
    ImGui::StyleColorsDark();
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
