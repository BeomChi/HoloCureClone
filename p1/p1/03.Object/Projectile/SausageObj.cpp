#include "pch.h"
#include "SausageObj.h"
#include "../../01.Manager/CollisionManager.h"
#include "../../01.Manager/ResourceManager.h"
#include "../../01.Manager/GameManager.h"
#include "../../01.Manager/SceneManager.h"
#include "../../02.Scene/Scene.h"
#include "../../03.Object/Entity/Entity.h"
#include "../../04.Component/Collision/BoxCollider.h"
#include "97.Engin/Component/Animation/Animator.h"
#include "97.Engin/Resource/Animation.h"
#include "97.Engin/Resource/Texture.h"

SausageObj::SausageObj()
{
}

SausageObj::~SausageObj()
{
}

void SausageObj::Init()
{


	// component
	{
		{
			_dirAni[DIR_LEFT] = RESOURCE->Get<Animation>(L"SausageLeft");
			_dirAni[DIR_RIGHT] = RESOURCE->Get<Animation>(L"SausageRight");

			_ani = new Animator();
			_ani->SetAnimation(_dirAni[DIR_RIGHT]);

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
			collider->SetShowDebug(false);
			AddComponent(collider);
			//SetCollider(collider);

			SCENE->GetCurrentScene()->GetCollisionManager()->AddCollider(collider);
		}
		
	}
	Super::Init();
}

void SausageObj::Update()
{
	Super::Update();

	if (_ani->GetCurrentAinmationEndIndex())
	{
		_isActivity = false;
	}
}

void SausageObj::Render(HDC hdc)
{
	Super::Render(hdc);

	//Utils::DrawCircle(hdc, _pos, _size);
}

void SausageObj::OnTriggerEnter(Collider* collider, Collider* other)
{
	if (other->GetGameObject()->GetEntityType() == EntityType::Monster)
	{
		static_cast<Entity*>(other->GetGameObject())->TakeDamage(_damageInfo);
		Knockback(collider->GetGameObject(), other->GetGameObject(), _knockbackForce);
		//cout << "데미지 들어감 : " << _damageInfo._finalDamage << endl;
	}
}



void SausageObj::Reset()
{
	_ani->Reset();
	
	//_collider->ClearCollisionMap();
}

void SausageObj::SetState(DirState dir)
{
	if (_dir == dir)
		return;

	_dir = dir;
	UpdateAnimation();
}

void SausageObj::UpdateAnimation()
{
	switch (_dir)
	{
	case DirState::Left:
		_ani->SetAnimation(_dirAni[DIR_LEFT]);
		//_ani->GetAnimator()->SetPivot({ 1,0.5f });

		//if (_collider)
		//	_collider->SetOffset({ -_renderSize.x * 0.5f, 0 });  // 왼쪽으로 이동
		break;
	case DirState::Right:
		_ani->SetAnimation(_dirAni[DIR_RIGHT]);
		//_ani->GetAnimator()->SetPivot({ 0,0.5f });

		//if (_collider)
		//	_collider->SetOffset({ _renderSize.x * 0.5f, 0 });   // 오른쪽으로 이동
		break;
	}
}
