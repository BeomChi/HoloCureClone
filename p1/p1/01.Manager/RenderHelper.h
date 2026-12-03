#pragma once


struct TransformData
{
	Matrix matWorld = Matrix::Identity;

};


struct CameraData
{
	Matrix matView = Matrix::Identity;
	Matrix matProjection = Matrix::Identity;
};

struct AnimationData
{
	Vec2 spriteOffset;
	Vec2 spriteSize;
	Vec2 textureSize;
	float useAnimation;
	float padding;
};

struct BarData
{
	float ratio = 1.f;
	Vec3 padding = Vec3(0.f, 0.f, 0.f);
};