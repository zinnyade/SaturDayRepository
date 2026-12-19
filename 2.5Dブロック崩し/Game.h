#pragma once
#include "Ball.h"
#include "Bar.h"
#include "BlockManager.h"
#include "Camera.h"
#include "Light.h"
#include "UI.h"

enum class GameState
{
    Playing,
    GameOver,
    Clear
};

class Game
{
public:
    Game();

    void Initialize();
    void Update(float deltaTime);
    void Draw() const;

private:
    void ResetGame();

    Ball ball;
    Bar bar;
    BlockManager blockManager;
    Camera camera;
    Light light;
    UI ui;

    GameState state;
    int lives;
};

