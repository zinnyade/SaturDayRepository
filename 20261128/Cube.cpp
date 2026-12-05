#include "Cube.h"

//コンストラクタ
Cube::Cube(VECTOR position, float size, unsigned int color)
{
	this->position = position;
	this->initialPosition = position;
	this->size = size;
	this->color = color;
}

//行列を使った移動
void Cube::Move(float x, float y, float z)
{
	MATRIX moveMatrix = MGetTranslate(VGet(x, y, z));

	//現在の座標に移動行列を適用
	position = VTransform(position, moveMatrix);
}

//Cubeの描画
void Cube::Draw() const
{
	VECTOR minPosition = {
		position.x - size,
		position.y - size,
		position.z - size
	};

	VECTOR maxPosition = {
		position.x + size,
		position.y + size,
		position.z + size
	};

	DrawCube3D(
		minPosition,
		maxPosition,
		color,GetColor(0,0,0),
		TRUE
	);
}

void Cube::Reset()
{
	position = initialPosition;
}

VECTOR Cube::GetPosition() const
{
	return position;
}