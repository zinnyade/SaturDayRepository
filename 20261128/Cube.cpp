#include "Cube.h"

Cube::Cube(VECTOR position, float size, unsigned int color)
{
	this->position = position;
	this->initialPosition = position;
	this->size = size;
	this->color = color;
}

void Cube::Move(float x, float y, float z)
{
	position.x += x;
	position.y += y;
	position.z += z;
}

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
		color,color,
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