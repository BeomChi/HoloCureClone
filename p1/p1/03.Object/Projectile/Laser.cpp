#include "pch.h"
#include "Laser.h"
#include "../../01.Manager/ResourceManager.h"
#include "../../01.Manager/TimeManager.h"
#include "../../01.Manager/CollisionManager.h"
#include "../../01.Manager/SceneManager.h"
#include "../../02.Scene/Scene.h"
#include "../../03.Object/Entity/Entity.h"
#include "../../04.Component/Collision/BoxCollider.h"
#include "97.Engin/Component/Animation/Animator.h"
#include "97.Engin/Resource/Animation.h"

Laser::Laser()
{

}

Laser::~Laser()
{

}

void Laser::Init()
{
	_laser[START] = RESOURCE->Get<Animation>(L"FuburaLaserStart");
	_laser[ATTACK] = RESOURCE->Get<Animation>(L"FuburaLaser");

	_ani = new Animator();
	_ani->SetAnimation(_laser[START]);

	BoxCollider* boxCollider = new BoxCollider();
	boxCollider->SetShowDebug(false);
	//SetCollider(boxCollider);

	Vec2 aniSize = _ani->GetCurrentKeyframe().size;
	Vec3 size = { aniSize.x,aniSize.y,1 };
	boxCollider->SetSize(size);

	SCENE->GetCurrentScene()->GetCollisionManager()->AddCollider(boxCollider);

	//Vec2Int size = _ani->GetAnimator()->GetInfo().size;
	//SetSize({ (float)size.x , (float)size.y});
	
	AddComponent(_ani);
	AddComponent(boxCollider);

	Super::Init();
}

void Laser::Update()
{
	Super::Update();

	float deltaTime = TIME->GetDeltaTime();
	_info._sumTime += deltaTime;
	_info._time += deltaTime;

	if (_info._time >= _info._duration)
		SetIsActivity(false);

	if (_ani->GetCurrentAinmationEndIndex())
	{
		SetState(LaserState::Fire);
	}
}

void Laser::Render(HDC hdc)
{
	Super::Render(hdc);
	
}

void Laser::Activate(Vec3 pos, float duration)
{
	GetTransform()->SetPosition(pos);
	_info._duration = duration;
	_info._time = 0;
	_info._sumTime = 0;
	SetState(LaserState::Start);

	SetIsActivity(true);
}


void Laser::OnTriggerStay(Collider* collider, Collider* other)
{
	if (_state == LaserState::Start)
		return;

	if (other->GetGameObject()->GetEntityType() == EntityType::Player)
	{
		//_sumTime += GET_SINGLE(TimeManager)->GetDeltaTime();

		if (_info._sumTime >= 1.f)
		{
			_info._sumTime = 0;
			static_cast<Entity*>(other->GetGameObject())->TakeDamage(_damageInfo);
			//cout << "데미지 들어감 : " << _damageInfo._finalDamage << endl;
		}
	}
}



void Laser::Reset()
{
}

void Laser::SetState(LaserState state)
{
	if (_state == state)
		return;

	_state = state;
	UpdateAnimation();
}

void Laser::UpdateAnimation()
{
	switch(_state)
	{
	case LaserState::Start:
		_ani->SetAnimation(_laser[START]);
		break;
	case LaserState::Fire:
		_ani->SetAnimation(_laser[ATTACK]);
		break;
	}
}
