#pragma once
#include "RenderHelper.h"
#include "Signal.hpp"

class MeshRenderer;
class Collider;

class RenderManager
{
public:
	RenderManager(ComPtr<ID3D11Device> device, ComPtr<ID3D11DeviceContext> deviceContext);
	~RenderManager();

	void Init();
	void Update(Graphics* graphics);

	void SetDebugEvent();

private:
	void PushCameraData();
	void PushUiCameraData();
	void PushTransformData();
	void PushAnimationData();

	void GettherRenderableObjects();
	void RenderObjects(vector<GameObject*> renderObject);

	void RenderPipelineStart(MeshRenderer* meshRenderer);

	void RenderColliderDebug();

	Matrix SetRenderScale(Vec2 size);

private:
	ComPtr<ID3D11Device> _device;
	ComPtr<ID3D11DeviceContext> _deviceContext;
	Pipeline* _pipeline;

private:
	CameraData _cameraData;
	ConstantBuffer<CameraData>* _cameraBuffer;

	TransformData _transformData;
	ConstantBuffer<TransformData>* _transformBuffer;

	AnimationData _animationData;
	ConstantBuffer<AnimationData>* _animationBuffer;

	Vec4 debugColor = Vec4(0.f, 1.f, 0.f, 1.f);
	ConstantBuffer<Vec4>* _debugColorBuffer;

	BarData _barData;
	ConstantBuffer<BarData>* _barBuffer;

private:
	RasterizerState* _rasterizerState;
	SamplerState* _samplerState;
	BlendState* _blendState;
	
private:
	vector<GameObject*> _renderObjects;
	vector<GameObject*> _renderUiObjects;
	vector<Collider*> _renderDebugColliders;

private:
	Matrix uiProjection;
	Connection _debugShow;
	bool _showColliderDebug = false;

private:
	MeshRenderer* _debugColliderRenderer = nullptr;
};

