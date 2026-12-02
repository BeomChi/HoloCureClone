#include "pch.h"
#include "Image.h"
#include "01.Manager/SceneManager.h"
#include "01.Manager/ResourceManager.h"
#include "04.Component/2D/SpriteRenderer.h"
#include "97.Engin/Resource/Sprite.h"
#include "97.Engin/Component/Renderer/MeshRenderer.h"


Image::Image()
{
	auto meshRenderer = new MeshRenderer(SCENE->GetGraphics()->GetDevice(),
		SCENE->GetGraphics()->GetDeviceContext());
	AddComponent(meshRenderer);

	auto material = RESOURCE->Get<Material>(L"Default");
	meshRenderer->SetMaterial(material);
	auto mesh = RESOURCE->Get<Mesh>(L"Rectangle");
	meshRenderer->SetMesh(mesh);

	auto spriteRenderer = new SpriteRenderer();
	AddComponent(spriteRenderer);

	_renderer = spriteRenderer;

	SetLayer(LAYER_UI);
}

Image::~Image()
{
}

void Image::Init()
{
	Super::Init();
}

void Image::Update()
{
	Super::Update();
	
}


void Image::Render(HDC hdc)
{
	
	/*if (_sprites)
	{
		Vec2Int size = _sprites->GetSize();
		Vector scale = GetScale();

		float renderSizeX = (float)size.x * scale.x;
		float renderSizeY = (float)size.y * scale.y;

		::TransparentBlt(hdc,
			(int32)_pos.x - _size.x / 2,
			(int32)_pos.y - _size.y / 2,
			renderSizeX,
			renderSizeY,
			_sprites->GetDC(),
			_sprites->GetPos().x,
			_sprites->GetPos().y,
			_sprites->GetSize().x,
			_sprites->GetSize().y,
			_sprites->GetTransparent());
	}
	else
	{
		Utils::DrawRect(hdc, _pos, _size.x, _size.y);
	}*/
}

void Image::SetSprite(Sprite* sprite)
{
	_sprite = sprite;
	
	if (_renderer == nullptr)
	{
		cout << "[DEBUG] Renderer Empty! " << endl;
		return;
	}

	_renderer->SetSprite(sprite);
	SetRenderSize(_renderer->GetSprite()->GetSize());
}

