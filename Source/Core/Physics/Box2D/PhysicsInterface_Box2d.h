//
// Created by addic on 2026/12/08.
//

#ifndef SHOOTER_RAYLIB_PHYSICSINTERFACE_BOX2D_H
#define SHOOTER_RAYLIB_PHYSICSINTERFACE_BOX2D_H

#include "../PhysicsInterface.h"
#include "box2d/id.h"
#include "box2d/types.h"

class PhysicsInteface
{};

class PhysicsBody2D_Box2D
{
public:
	void CreateBody(b2WorldId, const b2BodyDef* def);

};

#endif //SHOOTER_RAYLIB_PHYSICSINTERFACE_BOX2D_H