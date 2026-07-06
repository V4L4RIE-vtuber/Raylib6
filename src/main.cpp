#include "raylib.h"

// #define PLATFORM_WEB

#ifdef PLATFORM_WEB
#include <emscripten/emscripten.h>
#endif

const int screenWidth  = 720;
const int screenHeight = 720;

#ifdef PLATFORM_WEB
void UpdateDrawFrame() {
#else
inline void UpdateDrawFrame() {
#endif
  BeginDrawing();
  EndDrawing();
}

int main() {
  InitWindow(screenWidth, screenHeight, "UNTITLED GAMEJAM GAME");

#if defined(PLATFORM_WEB)
  emscripten_set_main_loop(UpdateDrawFrame, 0, 1);
#else
  SetTargetFPS(60);

  while (!WindowShouldClose()) {
    UpdateDrawFrame();
  }
#endif

  CloseWindow();

  return 0;
}
