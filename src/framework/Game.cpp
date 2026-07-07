#include "Game.hpp"
#include "raylib.h"

#ifdef PLATFORM_WEB
#include <emscripten/emscripten.h>
#endif

#if defined(PLATFORM_WEB)
void Game::_LoopW() {
  _Inst->Loop();
}
#endif

void Game::Init() {
  InitWindow(this->_Cfg.WidthHeight.first, this->_Cfg.WidthHeight.second, this->_Cfg.Title.c_str());
  SetTargetFPS(this->_Cfg.TargetFramerate);
}

int Game::Shutdown() {
  CloseWindow();
  return 0;
}

void Game::Loop() {
  BeginDrawing();
  ClearBackground(WHITE);
  this->_CurrentScene->Tick();
  EndDrawing();
}

int Game::Run(
    GameConfig cfg
) {

  this->_Cfg          = cfg;
  this->_CurrentScene = this->_Cfg._StartScene;
  this->Init();

#if defined(PLATFORM_WEB)
  emscripten_set_main_loop(&Game::_LoopW, cfg.TargetFramerate, 1);
#else
  while (!WindowShouldClose()) {
    Loop();
  }
#endif

  return this->Shutdown();
}