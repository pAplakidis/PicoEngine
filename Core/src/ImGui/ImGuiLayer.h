#pragma once

#include "Layer.h"

namespace PicoEngine
{
  class ImGuiLayer : public Layer
  {
  public:
    ImGuiLayer();
    ~ImGuiLayer() override = default;

    void OnAttach() override;
    void OnDetach() override;
    void OnEvent(Event &event) override;

    void Begin();
    void End();

    void SetBlockEvents(bool block)
    {
      m_BlockEvents = block;
    }

  private:
    bool m_BlockEvents = true;
  };
}
