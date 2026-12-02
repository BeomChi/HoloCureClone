#include "pch.h"
#include "FanBeamObj.h"
#include "../../01.Manager/GameManager.h"
#include "../../01.Manager/ResourceManager.h"
#include "../../01.Manager/SceneManager.h"
#include "../../01.Manager/CollisionManager.h"
#include "../../02.Scene/Scene.h"
#include "../../03.Object/Entity/Entity.h"
#include "../../04.Component/Collision/BoxCollider.h"
#include "97.Engin/Component/Animation/Animator.h"
#include "97.Engin/Resource/Animation.h"


FanBeamObj::FanBeamObj()
{
}

FanBeamObj::~FanBeamObj()
{
}

void FanBeamObj::Init()
{


	// component
	{
		{
			// 좌우 애니메이션 설정
			_dirAni[DIR_LEFT] = RESOURCE->Get<Animation>(L"FanBeamLeft");
			_dirAni[DIR_RIGHT] = RESOURCE->Get<Animation>(L"FanBeamRight");

			_ani = new Animator();
			_ani->Reset();
			SetState(DirState::Right);  // 초기 상태 설정 (예: 오른쪽 방향)

			// 크기를 애니메이션 크기에 맞춰서 설정 SetSize 함수 안에 RenderSize도 같이 설정해줌
			//Vec2Int size = _ani->GetAnimator()->GetInfo().size;
			//SetSize({ (float)size.x , (float)size.y });


			AddComponent(_ani);
		}
		// collider
		{
			// 콜라이더
			// 콜라이터 크기를 렌더 사이즈 맞춰서 설정해줌
			BoxCollider* collider = new BoxCollider();
			Vec2 aniSize = _ani->GetCurrentKeyframe().size;
			Vec3 size = { aniSize.x,aniSize.y,1 };
			collider->SetSize(size);
			AddComponent(collider);
			//SetCollider(collider);

			SCENE->GetCurrentScene()->GetCollisionManager()->AddCollider(collider);
		}

	}
	Super::Init();
}

void FanBeamObj::Update()
{
	Super::Update();

	// 애니메이션이 끝부분에 도달시 비활성화
	if (_ani->GetCurrentAinmationEndIndex())
	{
		_isActivity = false;
	}
}

//void FanBeamObj::Render(HDC hdc)
//{
//	Super::Render(hdc);
//
//	Utils::DrawRect(
//		hdc,
//		SCENE->WorldToScreen(GetPos()),
//		10,
//		10
//	);
//
//	//Utils::DrawCircle(hdc, _pos, _size);
//}

void FanBeamObj::OnTriggerEnter(Collider* collider, Collider* other)
{
	if (other->GetGameObject()->GetEntityType() == EntityType::Monster)
	{
		static_cast<Entity*>(other->GetGameObject())->TakeDamage(_damageInfo);
		//cout << "데미지 들어감 : " << _damageInfo._finalDamage << endl;
		_collsion.push_back(other);
	}
}

void FanBeamObj::OnTriggerStay(Collider* collider, Collider* other)
{
}

void FanBeamObj::OnTriggerExit(Collider* collider, Collider* other)
{
}

void FanBeamObj::Reset()
{
	_ani->Reset();
	_dir = DirState::LaserStatEnd;

	GetCollider()->ClearCollisionMap();
	//_collider->ClearCollisionMap();
	_collsion.clear();
}


// 상태 설정(여기서는 좌,우 방향)
void FanBeamObj::SetState(DirState dir)
{
	cout << "SetState : " << (int)dir << endl;
	if (_dir == dir)
		return;

	_dir = dir;
	UpdateAnimation();
}


// 상태에 따라 애니메이션 업데이트
void FanBeamObj::UpdateAnimation()
{
	switch (_dir)
	{
	case DirState::Left:
		/*cout
			<< "_renderSize.x = "
			<< _renderSize.x
			<< endl;

		cout
			<< "_collider = "
			<< (_collider != nullptr)
			<< endl;*/
		//cout << "UpdateAnimation Left" << endl;
		_ani->SetAnimation(_dirAni[DIR_LEFT]);
		//_ani->GetAnimator()->SetPivot({ 1,0.5f });

		//if (_collider)
		//	_collider->SetOffset(Vector{ -_renderSize.x * 0.5f, 0 });  // 왼쪽으로 이동
		break;
	case DirState::Right:
		/*cout
			<< "_renderSize.x = "
			<< _renderSize.x
			<< endl;

		cout
			<< "_collider = "
			<< (_collider != nullptr)
			<< endl;*/
		//cout << "UpdateAnimation Right" << endl;
		_ani->SetAnimation(_dirAni[DIR_RIGHT]);
		//_ani->GetAnimator()->SetPivot({ 0,0.5f });

		//if (_collider)
		//	_collider->SetOffset(Vector{ _renderSize.x * 0.5f, 0 });   // 오른쪽으로 이동
		break;
	}
}
