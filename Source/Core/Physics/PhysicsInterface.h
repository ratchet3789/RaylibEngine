#pragma once

#include "raylib.h"
#include "../Math/Vector.h"

enum BodyType
{
	Static = 0,
	Kinematic,
	Dynamic,
	Count
};

struct ContactID
{
	uint32_t Generation, Index1;
	uint16_t Padding, World0;
};

struct ManifoldPoint
{
	Vector2 AnchorA, AnchorB;
	float NormalImpulse, NormalVelocity, Persisted, Separation, TangentImpulse, TotalNormalImpulse, BaseSeperation;
	uint16_t ID;
};

struct Manifold
{
	Vector2 Normal;
	int PointCount;
	ManifoldPoint Points[2];
	float RollingImpulse;
};

struct WorldId
{
	uint16_t Generation, Index1;
};

struct InstanceId
{
	int32_t Index1;
	uint16_t Generation, World0;
};

struct BodyId : InstanceId {};
struct ShapeId : InstanceId {};
struct ChainId	 : InstanceId {};
struct JointId	 : InstanceId {};
struct ContactId : InstanceId {};

struct ContactData
{
	// Contact ID
	ContactID Id;
	// Manifold
	Manifold Manifold;
	// Shape ID A
	InstanceId ShapeA, ShapeB;
};

struct MotionLocks
{
	bool bMotionLock_AngularZ, bMotionLock_LinearX, bMotionLock_LinearY;
};

struct MassData
{
	Vector2 Center;
	float Mass, RotationalInertia;
};

struct BodyDefinition
{
	bool AllowFastRotation;
	float AngularDamping;
	float AngularVelocity;
	bool EnableContactRecycling;
	bool EnableSleep;
	float GravityScale;
	int InternalValue;
	bool IsAwake;
	bool IsBullet;
	bool IsEnabled;
	float LinearDamping;
	Vector2 LinearVelocity;
	MotionLocks Locks;
	const char* Name;
	Vector2 Position;
	Vector2 Rotation;
	float SafetyFactor;
	float SleepThreshold;
	BodyType Type;
};

class PhysicsInterface
{
	virtual void Initialize() = 0;
	virtual void Release() = 0;
	virtual void Tick();

	Vec3 Gravity{0,0,-9.81f};
	virtual Vec3 ConvertToEngineSafeVec3() = 0;
};

class IPhysicsWorld
{
	virtual ~IPhysicsWorld() = default;

	virtual void StepSimulation(float deltaTime) = 0;
	virtual void SetGravity(const Vec3& gravity) = 0;
	virtual Vec3 GetGravity() const = 0;

	virtual IPhysicsBody* CreateBody(const RigidbodyDesc& desc) = 0;
	virtual IPhysicsCharacter CreateCharacter(const CharacterDesc& desc) = 0;
	virtual IPhysicsJoint CreatePhysicsJoint(const JointDesc& desc) = 0;

	virtual void Raycast() const = 0;
	virtual void Overlap() const = 0;
	virtual void Sweep() const = 0;
	virtual void RemoveBody() const = 0;
	virtual void RemoveCharacter() const = 0;
	virtual void RemovePhysicsJoint() const = 0;

	/*
	 * Logging
	 * Print Version
	 *
	 * Collision:
	 * Shape Primitives
	 *	-> Circle
	 *	-> Capsule
	 *	-> Polygon
	 * Shape Point Test
	 * Raycast
	 * Shape Cast
	 * Distance
	 * Time of Impact
	 * Dynamic Tree
	 *
	 *	Simulation:
	 * IDs
	 * IS_NON_NULL/IS_NULL
	 * World
	 * b2_nullWorldId;
	 * b2World_Step
	 * b2_staticBody
	 * b2_kinematicBody
	 * b2_dynamicBody
	 *
	 * Linear Damping
	 * Angular Damping
	 * Gravity Scale
	 * Sleep Parameters
	 * Mass Data
	 *
	 * b2Body_GetShapeCount
	 * b2BodyEvents
	 *
	 *
	 */
};

class IPhysicsBody
{
	virtual ~IPhysicsBody() = default;

	virtual void SetTransform() = 0;
	virtual Transform GetTransform() const = 0;

	virtual void SetLinearVelocity(const Vec3& v) = 0;
	virtual Vec3 GetLinearVelocity() const = 0;

	virtual void SetAngularVelocity(const Vec3& v) = 0;
	virtual Vec3 GetAngularVelocity() const = 0;

	virtual void ApplyForce(const Vec3& force) = 0;
	virtual void ApplyImpulse(const Vec3& impulse) = 0;
	virtual void ApplyTorque(const Vec3& torque) = 0;

	virtual void SetMass(float mass) = 0;
	virtual float GetMass() const = 0;

	virtual void SetDampening(float linear, float angular) = 0;

	virtual void SetCollisionEnabled(bool enabled) = 0;
	virtual void SetKinematic(bool kinematic) = 0;

	virtual void SetUserData(void* user) = 0;
	virtual void* GetUserData() const = 0;
};

class IPhysicsCharacter
{
	virtual ~IPhysicsCharacter() = default;

	virtual void SetTransfomr(const Transform& xf) = 0;
	virtual Transform GetTransform() const = 0;

	virtual bool Move(const Vec3 displacement, float dt) = 0;

	virtual void SetSlopeLimit(float radians) = 0;
	virtual void SetStepHeight(float height) = 0;
	virtual void SetCapsuleDimensions(float radius, float height) = 0;

	virtual bool IsGrounded() const = 0;

	virtual void SetUserData(void* user) = 0;
	virtual void* GetUserData() const = 0;
};

class IPhysicsJoint
{
	virtual ~IPhysicsJoint() = default;

	virtual void SetBreakForce(float force) = 0;
	virtual void SetBreakTorque(float torque) = 0;

	virtual void EnableCollisionBetweenBodies(bool enable) = 0;

	virtual void SetUserData(void* user) = 0;
	virtual void* GetUserData() const = 0;
};

class IPhysicsDebugDraw
{
	virtual ~IPhysicsDebugDraw() = default;

	virtual void DrawLine(const Vec3& pointA, const Vec3& pointB, const Color& color) = 0;
	virtual void DrawBox(const Transform& xf, const Vec3& halfExtent, const Color& color) = 0;
	virtual void DrawSphere(const Transform& xf, float radius, const Color& color) = 0;
	virtual void DrawCapsule(const Transform& xf, float radius, float height, const Color& color) = 0;
};

class IPhysicsQuery
{
	virtual ~IPhysicsQuery() = default;
};

class IPhysicsEvent
{

};