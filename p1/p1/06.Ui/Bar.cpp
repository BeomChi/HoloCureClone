#include "pch.h"
#include "Bar.h"
#include "01.Manager/SceneManager.h"
#include "01.Manager/ResourceManager.h"
#include "97.Engin/Resource/Sprite.h"
#include "97.Engin/Component/Renderer/MeshRenderer.h"

Bar::Bar()
{
	auto meshRenderer = GetMeshRenderer();
	auto mesh = RESOURCE->Get<Mesh>(L"BarRectangle");
	meshRenderer->SetMesh(mesh);
}

Bar::~Bar()
{
}

void Bar::Init()
{
	Super::Init();
}

void Bar::Update()
{
	Super::Update();

}

void Bar::Render(HDC hdc)
{
	//if (_sprites == nullptr)
	//	return;

	//float ratio = _currentValue / _maxValue;
	//int fullWidth = _sprites->GetSize().x;
	//int fullHeight = _sprites->GetSize().y;

	//int srcWidth = static_cast<int>(fullWidth * ratio);
	//int dstWidth = static_cast<int>(_size.x * ratio);

	//::TransparentBlt(
	//	hdc,
	//	(int32)_pos.x,					// 왼쪽 정렬을 위해 얘는 사이즈의 반 값을 안뺌
	//	(int32)_pos.y - _size.y / 2,
	//	dstWidth,
	//	(int32)_size.y,
	//	_sprites->GetDC(),
	//	_sprites->GetPos().x,
	//	_sprites->GetPos().y,
	//	srcWidth,
	//	fullHeight,
	//	_sprites->GetTransparent());
	
}

void Bar::SetValue(float current, float max)
{
	cout << "[Bar::SetValue] 호출됨: " << current << " / " << max << endl;
	_currentValue = current;
	_maxValue = max;

	UpdateBar();
}

void Bar::SetBarLength(float length)
{
	_barLength = length;

	Vec3 scale = GetTransform()->GetScale();
	scale.x = length;
	GetTransform()->SetScale(scale);

	UpdateBar();
}

void Bar::UpdateBar()
{
	if (_maxValue <= 0.f)
		return;

	float ratio = GetRatio();

	// X축 길이만 비율 조정 (Y는 고정)
	GetTransform()->SetScale({ _barLength * ratio,1.f,1.f });
}

float Bar::GetRatio()
{
	if (_maxValue <= 0.f)
		return 0.f;

	return clamp(_currentValue / _maxValue, 0.f, 1.f);

}

//void Bar::SetOriginPos(Vec2 pos)
//{
//	_originPos = pos;
//	SetPos(_originPos);
//}

