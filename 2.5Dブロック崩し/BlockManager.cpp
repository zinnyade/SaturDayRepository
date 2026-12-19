#include "BlockManager.h"
#include "Ball.h"
#include "Collision.h"
#include "Config.h"

BlockManager::BlockManager()
{
	CreateBlocks();
}

void BlockManager::CreateBlocks()
{
	blocks.clear();

	const VECTOR halfSize = VGet(
		Config::BLOCK_WIDTH * 0.5f,
		Config::BLOCK_HEIGHT * 0.5f,
		Config::BLOCK_DEPTH * 0.5f
	);

	const unsigned int colors[] = {
		GetColor(255,90,90),
		GetColor(255,170,60),
		GetColor(255,230,70),
		GetColor(90,210,120),
		GetColor(80,160,255)
	};

	for (int y = 0; y < Config::BLOCK_ROW; ++y)
	{
		for (int x = 0; x < Config::BLOCK_COLUMN; ++x)
		{
			VECTOR center = VGet(
				Config::BLOCK_START_X + x * Config::BLOCK_SPACE_X,
				Config::BLOCK_START_Y - y * Config::BLOCK_SPACE_Y,
				0.0f
			);

			blocks.emplace_back(center, halfSize, colors[y & 5]);

		}
	}


}

void BlockManager::Update(Ball& ball)
{
	// 1回の更新で複数のブロックを同時に壊さないよう、最初の衝突で抜ける
	for (Block& block : blocks)
	{
		if (Collision::CheckBallAndBlock(ball, block))
			break;
	}
}

void BlockManager::Draw() const
{
	for (const Block& block : blocks)
		block.Draw();
}

int BlockManager::GetAliveCount() const
{
	int count = 0;
	for (const Block& block : blocks)
		if (block.IsAlive()) ++count;

	return count;
}

