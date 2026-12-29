//
// Created by addic on 2026/12/10.
//

#ifndef SHOOTER_RAYLIB_STATICMESH_H
#define SHOOTER_RAYLIB_STATICMESH_H
#include "BoundingBox.h"
#include "raylib.h"

class StaticMesh
{

private:
	Model Mdl;
	AABB Bounds;
};


#endif //SHOOTER_RAYLIB_STATICMESH_H