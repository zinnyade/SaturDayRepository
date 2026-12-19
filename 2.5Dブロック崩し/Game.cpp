#include "Game.h"
#include "Collision.h"
#include "Config.h"
#include "DxLib.h"

Game::Game()
    : state(GameState::Playing),
    lives(Config::INITIAL_LIVES)
{}

void Game::Initialize()
{
    light.Initialize();
    camera.Initialize();
    ResetGame();
}

void Game::ResetGame()
{
    ball.Reset();
    blockManager.CreateBlocks();
    lives = Config::INITIAL_LIVES;
    state = GameState::Playing;
}

void Game::Update(float deltaTime)
{
    // 終了状態ではEnterキーで最初からやり直す
    if (state != GameState::Playing)
    {
        if (CheckHitKey(KEY_INPUT_RETURN))
            ResetGame();
        return;
    }

    bar.Update(deltaTime);
    ball.Update(deltaTime);

    // 壁、バー、ブロックの順に衝突を確認する
    Collision::CheckBallAndWalls(ball);
    Collision::CheckBallAndBar(ball, bar);
    blockManager.Update(ball);

    // 画面下へ落ちたらライフを減らす（下側の壁では跳ね返さない）
    if (ball.GetPosition().y + ball.GetRadius() < Config::WALL_BOTTOM)
    {
        --lives;

        if (lives <= 0)
        {
            state = GameState::GameOver;
        }
        else
        {
            ball.Reset();
        }
    }

    if (blockManager.GetAliveCount() == 0)
        state = GameState::Clear;
}

void Game::Draw() const
{
    // プレイエリアの枠を4本の3Dラインで描画する
    const int frameColor = GetColor(100, 100, 120);
    const float z = 20.0f;
    DrawLine3D(VGet(Config::WALL_LEFT, Config::WALL_BOTTOM, z),
        VGet(Config::WALL_RIGHT, Config::WALL_BOTTOM, z), frameColor);
    DrawLine3D(VGet(Config::WALL_RIGHT, Config::WALL_BOTTOM, z),
        VGet(Config::WALL_RIGHT, Config::WALL_TOP, z), frameColor);
    DrawLine3D(VGet(Config::WALL_RIGHT, Config::WALL_TOP, z),
        VGet(Config::WALL_LEFT, Config::WALL_TOP, z), frameColor);
    DrawLine3D(VGet(Config::WALL_LEFT, Config::WALL_TOP, z),
        VGet(Config::WALL_LEFT, Config::WALL_BOTTOM, z), frameColor);

    blockManager.Draw();
    bar.Draw();
    ball.Draw();

    ui.Draw(lives, blockManager.GetAliveCount());

    if (state == GameState::GameOver)
        ui.DrawMessage("GAME OVER  -  Press Enter");
    else if (state == GameState::Clear)
        ui.DrawMessage("CLEAR!  -  Press Enter");
}
