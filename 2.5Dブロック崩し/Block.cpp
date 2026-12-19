#include "Block.h"

Block::Block(const VECTOR& center, const VECTOR& size, unsigned int drawColor)
	: position(center), halfSize(size),color(drawColor), isAlive(true)
{}

void Block::Draw() const
{
	if (!isAlive) return;

	VECTOR minPos = VSub(position, halfSize);
	VECTOR maxPos = VAdd(position, halfSize);
	DrawCube3D(minPos, maxPos, color, GetColor(30, 30, 30), TRUE);
}

bool Block::IsAlive() const { return isAlive; }
void Block::Destroy() { isAlive = false; }
VECTOR Block::GetPosition() const { return position; }
VECTOR Block::GetHalfSize() const { return halfSize; }


