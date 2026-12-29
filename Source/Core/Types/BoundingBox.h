//
// Created by addic on 2026/12/10.
//

#ifndef SHOOTER_RAYLIB_BOUNDINGBOX_H
#define SHOOTER_RAYLIB_BOUNDINGBOX_H
#include "raylib.h"
#include "Core/Math/Vector.h"

struct AABB
{
	INTRNL_Vector3<float> Min{};
	INTRNL_Vector3<float> Max{};
};

struct AABB2D
{
	INTRNL_Vector2<float> LowerBound;
	INTRNL_Vector2<float> UpperBound;
};

#endif //SHOOTER_RAYLIB_BOUNDINGBOX_H