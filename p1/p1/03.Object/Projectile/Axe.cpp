#include "pch.h"
#include "Axe.h"
#include "../../01.Manager/TimeManager.h"
#include "../../01.Manager/CollisionManager.h"
#include "../../01.Manager/ResourceManager.h"
#include "../../01.Manager/SceneManager.h"
#include "../../02.Scene/Scene.h"
#include "../../03.Object/Entity/Entity.h"
#include "../../04.Component/Collision/BoxCollider.h"
#include "97.Engin/Component/Animation/Animator.h"
#include "97.Engin/Resource/Animation.h"

Axe::Axe()
{
}

Axe::~Axe()
{
}

void Axe::Init()
{

	// component
	{
		{
			_animation = RESOURCE->Get<Animation>(L"PsychoAxe");
			_ani = new Animator();
			_ani->SetAnimation(_animation);

			//Vec2Int size = _ani->GetAnimator()->GetInfo().size;
			//SetSize({ (float)size.x , (float)size.y });


			AddComponent(_ani);
		}
		// collider
		{
			BoxCollider* collider = new BoxCollider();
			Vec2 aniSize = _ani->GetCurrentKeyframe().size;
			Vec3 size = { aniSize.x,aniSize.y,1 };
			collider->SetSize(size);
			//collider->SetShowDebug(true);
			AddComponent(collider);
			//SetCollider(collider);

			SCENE->GetCurrentScene()->GetCollisionManager()->AddCollider(collider);
		}
		
	}
	Super::Init();
}

void Axe::Update()
{
	Super::Update();

	float deltaTime = TIME->GetDeltaTime();
	_info._sumTime += deltaTime;

	
	float angle = _angle - _info._sumTime * _angularSpeed;
	float radius = _baseRadius + _info._sumTime * _radiusGrowth;

	Vec3 center = _startPos; // 시작 위치

	Vec3 offset =
	{
		cosf(angle) * radius,
		sinf(angle) * radius,
		0
	};

	GetTransform()->SetPosition(center + offset);
	
	if (_info._sumTime >= _info._duration)
	{
		SetIsActivity(false);
	}
	

}

void Axe::Render(HDC hdc)
{
	Super::Render(hdc);
}

void Axe::OnTriggerEnter(Collider* collider, Collider* other)
{
	if (other->GetGameObject()->GetEntityType() == EntityType::Monster)
	{
		static_cast<Entity*>(other->GetGameObject())->TakeDamage(_damageInfo);
		//cout << "데미지 들어감 : " << _damageInfo._finalDamage << endl;
	}
}



void Axe::Reset()
{
	_info._sumTime = 0;

	Vector _startPos = {};
	_ani->Reset();
}


