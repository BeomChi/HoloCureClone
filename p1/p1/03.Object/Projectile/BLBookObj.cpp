#include "pch.h"
#include "BLBookObj.h"
#include "../../01.Manager/TimeManager.h"
#include "../../01.Manager/SceneManager.h"
#include "../../01.Manager/CollisionManager.h"
#include "../../01.Manager/ResourceManager.h"
#include "../../02.Scene/Scene.h"
#include "../../03.Object/Entity/Entity.h"
#include "../../04.Component/Collision/BoxCollider.h"
#include "../../04.Component/2D/SpriteRenderer.h"
#include "97.Engin/Resource/Sprite.h"
#include "97.Engin/Resource/Texture.h"

BLBookObj::BLBookObj()
{
}

BLBookObj::~BLBookObj()
{
	_spriteRenderer = nullptr;
}

void BLBookObj::Init()
{
	// component
	{
		{
			Sprite* sprite = RESOURCE->Get<Sprite>(L"BLBook");
			_spriteRenderer = new SpriteRenderer();
			_spriteRenderer->SetSprite(sprite);
			//SetSize({ (float)sprite->GetSize().x, (float)sprite->GetSize().y });


			AddComponent(_spriteRenderer);
		}
		// collider
		{
			BoxCollider* collider = new BoxCollider();
			Vec2 spriteSize = _spriteRenderer->GetSprite()->GetSize();
			Vec3 size = { spriteSize.x,spriteSize.y,1 };
			collider->SetSize(size);
			collider->SetShowDebug(false);

			AddComponent(collider);
			//SetCollider(collider);

			SCENE->GetCurrentScene()->GetCollisionManager()->AddCollider(collider);
		}
		
	}
	Super::Init();
}

void BLBookObj::Update()
{
	Super::Update();

	//float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
	 
	//_sumTime += deltaTime;

	//if (_sumTime >= _info._duration)
	{
		//SetIsActivity(false);
	}
}

void BLBookObj::Render(HDC hdc)
{
	Super::Render(hdc);
}

void BLBookObj::OnTriggerEnter(Collider* collider, Collider* other)
{
	if (other->GetGameObject()->GetEntityType() == EntityType::Monster)
	{
		static_cast<Entity*>(other->GetGameObject())->TakeDamage(_damageInfo);
		//cout << "데미지 들어감 : " << _damageInfo._finalDamage << endl;

	}
}

void BLBookObj::OnTriggerExit(Collider* collider, Collider* other)
{
}

void BLBookObj::Reset()
{
	_info._sumTime = 0.f;
}
