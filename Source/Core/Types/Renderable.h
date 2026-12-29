//
// Created by addic on 2026/12/10.
//

#ifndef SHOOTER_RAYLIB_RENDERABLE_H
#define SHOOTER_RAYLIB_RENDERABLE_H
#include "Tools/VectorDyn.h"
#include "BoundingBox.h"
#include "raylib.h"
#include <vector>

// https://bruop.github.io/frustum_culling/

class Renderable
{
	virtual void Render() = 0;

	inline bool IsWithinBounds(const Camera &Cam, const std::vector<Matrix> transforms, std::vector<AABB> aabbList,
								std::vector<uint32_t> &visibleList)
	{
		Matrix VP = Cam.projection * Cam.fovy;
		for (size_t i = 0; i < aabbList.size(); i++)
		{
			Matrix MVP = VP * transforms[i];

			const AABB &aabb = aabbList[i];
			if (TestBoundingBoxAgainstFrustum(MVP, aabb))
			{
				visibleList.push_back(i);
			}
		}
	}

	bool TestBoundingBoxAgainstFrustum(Matrix &MVP, const AABB &aabb)
	{
		// Use Min Max to define eight corners
		INTRNL_Vector4 Corners[8] = {
			{aabb.Min.X, aabb.Min.Y, aabb.Min.Z, 1.0f},
			{aabb.Max.X, aabb.Min.Y, aabb.Min.Z, 1.0f},
			{aabb.Min.X, aabb.Max.Y, aabb.Min.Z, 1.0f},
			{aabb.Max.X, aabb.Max.Y, aabb.Min.Z, 1.0f},

			{aabb.Min.X, aabb.Min.Y, aabb.Max.Z, 1.0f},
			{aabb.Max.X, aabb.Min.Y, aabb.Max.Z, 1.0f},
			{aabb.Min.X, aabb.Max.Y, aabb.Max.Z, 1.0f},
			{aabb.Max.X, aabb.Max.Y, aabb.Max.Z, 1.0f}
		};

		bool bInside{false};

		for (size_t corner_idx = 0; corner_idx < 8; corner_idx++)
		{
			vec4 corner = MVP * Corners[corner_idx];
			inside = inside || (within(-corner.w, corner.x, corner.w) &&
								within(-corner.w, corner.y, corner.w) &&
								within(0.0f, corner.z, corner.w));
		}
		return inside;
	};
};

#endif //SHOOTER_RAYLIB_RENDERABLE_H
