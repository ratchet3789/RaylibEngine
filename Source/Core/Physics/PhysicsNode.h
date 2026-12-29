//
// Created by addic on 2026/12/08.
//

#ifndef SHOOTER_RAYLIB_PHYSICSNODE_H
#define SHOOTER_RAYLIB_PHYSICSNODE_H
#include "PhysicsInterface.h"
#include "box2d/id.h"
#include "box2d/types.h"
#include "Core/Nodes/Node.h"

class PhysicsBody2D : Node
{
public:
	int BodyID;

	// Create Body
	// Destroy Body
	// Is Valid
	void CreateBody(BodyDefinition Def);

	void DestroyBody(BodyId Id);

	bool BodyIsValid(BodyId Id);

	// Get Type
	BodyType GetType(BodyId Id);

	// Set Type
	void SetType(BodyId Id);

	// Set Name
	void SetName(BodyId Id, const char *NewName);

	// Get Name
	const char *GetName(BodyId Id);

	// Get Position
	Vector2 Position;
	// Get Rotation
	Quaternion Rotation;

	// Get Transform
	Transform GetTransform(BodyId Id);

	// Set Transform
	void SetTransform(BodyId Id, Transform NewTM);

	Transform TM;

	// Get Local Point
	Vector2 GetPointLocalPosition(BodyId Id, Vector2 LocalPoint);

	// Get World Point
	Vector2 GetPointWorldPosition(BodyId Id, Vector2 WorldPoint);

	// Get Local Vector
	Vector2 LocalPosition;
	// Get World Vector
	Vector2 WorldPosition;

	// Get Linear Velocity
	// Set Linear Velocity
	Vector2 LinearVelocity;

	// Get Angular Velocity
	// Set Angular Velocity
	float AngularVelocity;

	// Set Target Transform
	void SetTargetTransform(BodyId BodyId, Transform Target, float TimeStep, bool bWake);

	// Get Local Point Velocity
	Vector2 GetLocalPointVelocity(BodyId Id, Vector2 LocalPoint);

	// Get World Point Velocity
	Vector2 GetWorldPointVelocity(BodyId Id, Vector2 WorldPoint);

	// Apply Force
	void ApplyForce(BodyId Id, Vector2 Force, Vector2 Point, bool bWake);

	// Apply Force To Center
	void ApplyForceToCenter(BodyId Id, Vector2 Force, bool bWake);

	Vector2 Velocity;

	// Apply Torque
	void ApplyTorque(BodyId Id, float Torque, bool bWake);

	float Torque;

	// Clear Forces
	void ClearForces(BodyId Id);

	// Apply Linear Impulse
	void ApplyLinearImpulse(BodyId Id, Vector2 Impulse, Vector2 Point, bool bWake);

	// Apply Linear Impulse To Center
	void ApplyLinearImplseToCenter(BodyId Id, Vector2 Impulse, bool bWake);

	// Apply Angular Impulse
	void ApplyAngularImpulse(BodyId Id, float Impulse, bool bWake);

	// Get Mass
	// Get Rotational Inertia
	// Get Local Center
	// Get World Center
	// Set Mass Data
	// Get Mass Data
	MassData Mass;

	// Update Mass From Shapes
	void UpdateMassFromShapes(BodyId Id);

	// Set Linear Damping
	void SetLinearDamping(BodyId Id, float LinearDamping);

	// Get Linear Damping
	float GetLinearDamping(BodyId Id);

	float LinearDamping;

	// Set Angular Damping
	void SetAngularDamping(BodyId Id, float AngularDamping);

	// Get Angular Damping
	float GetAngularDamping(BodyId Id);

	float AngularDamping;

	// Set Gravity Scale
	void SetGravityScale(BodyId Id, float GravityScale);

	float GravityScale;

	// Is Awake
	bool IsAwake(BodyId Id);

	// Set Awake
	void SetAwake(BodyId Id, bool bAwake);

	// Wake Touching
	void WakeTouchingBodies(BodyId Id);

	// Enable Sleeping
	void EnableSleeping(BodyId Id, bool bEnableSleep);

	// Is Sleeping Enabled
	bool IsSleepingEnabled(BodyId Id);

	// Set Sleep Threshold
	void SetSleepThreshold(BodyId Id, float SleepThreshold);

	// Get Sleep Threshold
	float GetSleepThreshold(BodyId Id);

	bool bCanSleep;
	float SleepThreshold;

	// Set Safety Factor
	void SetSafetyFactor(BodyId Id, float SafetyFactor);

	// Get Safety Factor
	float GetSafetyFactor(BodyId Id);

	float SafetyFactor;

	// Is Enabled
	bool IsEnabled(BodyId Id);

	// Disable
	void Disable(BodyId Id);

	// Enable
	void Enable(BodyId Id);

	// Set Motion Locks
	void SetMotionLocks(BodyId Id, MotionLocks Locks);

	MotionLocks GetMotionLocks(BodyId Id);

	// Set Bullet
	void SetBullet(BodyId Id, bool bBullet);

	// Is Bullet
	bool GetBullet(BodyId Id);

	bool bBullet;

	// Enable Contact Recycling
	void EnableContactRecycling(BodyId Id, bool bContactRecyclingEnabled);

	// Is Contact Recycling Enabled
	bool IsContactRecyclingEnabled(BodyId Id);

	bool bContactRecyclingEnabled;

	// Enable Contact Events
	void EnableContactEvents(BodyId Id, bool bEnableContactEvents);

	// Enable Hit Events
	void EnableHitEvents(BodyId Id, bool bHitEventsEnabled);

	// Get Shape Count
	int GetShapeCount(BodyId Id);

	// Get Shapes
	int GetShapes(BodyId Id, std::vector<ShapeId> &Shapes, int Capacity);

	std::vector<ShapeId> Shapes;

	// Get Joint Count
	int GetJointCount(BodyId Id);

	// Get Joints
	int GetJoints(BodyId Id, std::vector<JointId> &Joints, int Capacity);

	std::vector<JointId> Joints;

	// Get Contact Capacity
	int GetContactCapacity(BodyId Id);

	// Get Contact Data
	int GetContactData(BodyId Id, std::vector<ContactData> &ContactData, int Capacity);

	std::vector<ContactData> Contacts;

	// Compute Bounds
	AABB2D ComputeBounds(BodyId Id);

	AABB2D Bounds;

	// Get Min Extent
	float GetMinExtent(BodyId Id);

	// Get Max Extent
	float GetMaxExtent(BodyId Id);

	float MinExtent;
	float MaxExtent;

	// Get Max Extent From Origin
	float GetMaxExtentFromOrigin(BodyId Id);

	float MaxExtentFromOrigin;
};

#endif //SHOOTER_RAYLIB_PHYSICSNODE_H
