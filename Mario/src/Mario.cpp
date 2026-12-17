#include "PicoEngine.h"

#include "GameLayer.h"

class MarioApplication : public PicoEngine::Application
{
public:
  MarioApplication()
  {
    PushLayer(new GameLayer());
  }
};

int main()
{
  PicoEngine::Log::Init();
  MarioApplication app;
  app.Run();
  return 0;
}
