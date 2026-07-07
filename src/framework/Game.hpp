#pragma once

#include "IScene.hpp"
#include <string>

struct GameConfig {
  std::string         Title;
  std::pair<int, int> WidthHeight;
  int                 TargetFramerate;
  IScene*             _StartScene;
};

class Game {

#ifdef PLATFORM_WEB
  static Game* _Inst;
  static void  _LoopW();
#endif

private:
  IScene* _CurrentScene;
  IScene* _NextScene;
  bool    _TransitionToNextScene;

  GameConfig _Cfg;

  void Init();
  int  Shutdown();
  void Loop();

public:
  int Run(GameConfig cfg);
};