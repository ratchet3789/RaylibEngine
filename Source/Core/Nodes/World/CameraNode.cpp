// Created by Coby on 2026/05/23.

#include "CameraNode.h"


void CameraNode::BeginPlay()
{
	m_Camera.position = VECTOR3_TO_RAYLIB(m_OriginPosition);
	m_Camera.target = VECTOR3_TO_RAYLIB(m_Forward);
	m_Camera.up = VECTOR3_TO_RAYLIB(m_Up);
	m_Camera.fovy = m_Fov;
	m_Camera.projection = m_Projection;
}

void CameraNode::Tick(float DeltaTime)
{
	Node::Tick(DeltaTime);
	/*
	 * Given V = XYZ (w=1) as a Vertex
	 * Given M as a 4x4 Projection Matrix (The camera?)
	 *
	 * V*X
	 * or
	 * x*m11 + y*m2 + z*m3 + w*mA4
	 * x*m12 + y*m2 + z*m3 + w*mA4
	 * x*m13 + y*m2 + z*m3 + w*mA4
	 * x*m14 + y*m2 + z*m3 + w*mA4
	 *
	 * =
	 *
	 * DOT(v, col1)
	 * DOT(v, col2)
	 * DOT(v, col3)
	 * DOT(v, col4)
	 *
	 *
	 *
	 */
}

void CameraNode::KeyPressed(KeyboardKey Key)
{
	Node::KeyPressed(Key);
}
