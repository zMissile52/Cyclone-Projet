#include "Game.h"

#include "raylib.h"

#include "InputController.h"
#include "TestScene.h"

void Game::Run()
{
    InitWindow(1280, 720, "Siege Lab");
    SetTargetFPS(60);

    InputController input;
    TestScene scene;
    scene.Initialize();

    while (!WindowShouldClose())
    {
        const float frame_dt = GetFrameTime();
        const InputSnapshot snapshot = input.Capture();

        scene.Update(frame_dt, snapshot);
        scene.Draw();
    }

    CloseWindow();
}