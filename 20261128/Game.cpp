#include "Game.h"
#include "Config.h"

#include "DxLib.h"

Game::Game()
{
	selectedIndex = 0;

	reverseDrawOrder = false;

	//Zバッファを有効にする
	useZBuffer = true;

	previousTKey = false;
	previousRKey = false;
	previousBKey = false;

	cameraY = Config::CAMERA_Y;
}

void Game::Init()
{
	//Zバッファの設定
	SetUseZBuffer3D(TRUE);
	SetWriteZBuffer3D(TRUE);

	//Cubeを生成
	//赤色
	cubes.push_back(std::make_shared<Cube>(VGet(0.0f, 0.0f, 400.0f),
		Config::CUBE_SIZE, GetColor(255, 0, 0))
	);
	//青色
	cubes.push_back(std::make_shared<Cube>(VGet(0.0f, 0.0f, 700.0f),
		Config::CUBE_SIZE, GetColor(0, 0, 255))
	);
	//緑色
	cubes.push_back(std::make_shared<Cube>(VGet(0.0f, 0.0f, 1000.0f),
		Config::CUBE_SIZE, GetColor(0, 255, 0))
	);
	UpdateCamera();
}

//カメラの更新
void Game::UpdateCamera()
{
	//カメラの位置
	VECTOR cameraPosition = {
		Config::CAMERA_X,
		cameraY,
		Config::CAMERA_Z
	};
	//カメラの方向
	VECTOR targetPosition = {
		Config::TARGET_X,
		cameraY - Config::CAMERA_Y,
		Config::TARGET_Z
	};
	//カメラのY軸をプラス方向として自動算出
	SetCameraPositionAndTarget_UpVecY
	(
		cameraPosition, targetPosition
	);

}

void Game::UpdateInput()
{
	//操作対象の選択
	if (CheckHitKey(KEY_INPUT_1))
	{
		selectedIndex = 0;
	}
	if (CheckHitKey(KEY_INPUT_2))
	{
		selectedIndex = 1;
	}
	if (CheckHitKey(KEY_INPUT_3))
	{
		selectedIndex = 2;
	}

	//選択中のCube
	std::shared_ptr<Cube> selectedCube = cubes[selectedIndex];

	// W:奥へ移動
	if (CheckHitKey(KEY_INPUT_W))
	{
		selectedCube->Move(0.0f, 0.0f, Config::MOVE_SPEED);
	}
	
	// A:左へ移動
	if (CheckHitKey(KEY_INPUT_A))
	{
		selectedCube->Move(-Config::MOVE_SPEED, 0.0f, 0.0f);
	}
	
	// S:手前へ移動
	if (CheckHitKey(KEY_INPUT_S))
	{
		selectedCube->Move(0.0f, 0.0f, -Config::MOVE_SPEED);
	}
	
	// D:右へ移動
	if (CheckHitKey(KEY_INPUT_D))
	{
		selectedCube->Move(Config::MOVE_SPEED, 0.0f, 0.0f);
	}

	//カメラの上下移動
	if (CheckHitKey(KEY_INPUT_UP))
	{
		cameraY += Config::MOVE_SPEED;
	}

	if (CheckHitKey(KEY_INPUT_DOWN))
	{
		cameraY -= Config::MOVE_SPEED;
	}

	//Tの描画順を入れ替える
	bool tKey = CheckHitKey(KEY_INPUT_T);

	if (tKey && !previousTKey)
	{
		reverseDrawOrder = !reverseDrawOrder;
	}
	previousTKey = tKey;
	//
	bool bKey = CheckHitKey(KEY_INPUT_B);

	if (bKey && !previousBKey)
	{
		useZBuffer = !useZBuffer;

		SetUseZBuffer3D(useZBuffer);
		SetWriteZBuffer3D(useZBuffer);
	}

	previousBKey = bKey;

	//R:初期化する
	bool rKey = CheckHitKey(KEY_INPUT_R);
	if (rKey && !previousRKey)
	{
		ResetObjects();
	}
	previousRKey = rKey;



}

//リセット
void Game::ResetObjects()
{
	for (auto& cube : cubes)
	{
		cube->Reset();
	}

	selectedIndex = 0;
	reverseDrawOrder = false;
	useZBuffer = true;

	SetUseZBuffer3D(TRUE);
	SetWriteZBuffer3D(TRUE);

	cameraY = Config::CAMERA_Y;

}

//更新
void Game::Update() 
{
	UpdateInput();
	UpdateCamera();

}

//Cubeの描画
void Game::DrawObjects()
{
	if (!reverseDrawOrder)
	{
		//通常の描画順
		for (auto& cube : cubes)
		{
			cube->Draw();
		}
	}
	else
	{
		//逆の描画順
		for (int i = static_cast<int>(cubes.size()) - 1; i >= 0; i--)
		{
			cubes[i]->Draw();
		}
	}
}

void Game::Draw()
{
	DrawObjects();
}

void Game::Run()
{
	//画面設定
	SetGraphMode(Config::SCREEN_WIDTH, Config::SCREEN_HEIGHT, 32);

	// DxLib初期化
	if (DxLib_Init() == -1) { return; }

	//裏画面に描画
	SetDrawScreen(DX_SCREEN_BACK);

	Init();

	//ゲームループ
	while (ProcessMessage() == 0)
	{
		if (CheckHitKey(KEY_INPUT_ESCAPE))
		{
			break;
		}

		//画面をクリア
		ClearDrawScreen();

		//更新
		Update();

		//描画
		Draw();

		//画面更新
		ScreenFlip();

	}

	DxLib_End();

}


