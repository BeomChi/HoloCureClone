#include "pch.h"
#include "EquipmentSelectSlotUi.h"
#include "../../01.Manager/ResourceManager.h"
#include "../../01.Manager/EquipmentManager.h"
#include "../../01.Manager/GameManager.h"
#include "../../01.Manager/SceneManager.h"
#include "../../02.Scene/Scene.h"
#include "../../03.Object/Item/Equipment/Equipment.h"
#include "../../03.Object/Entity/Player/Player.h"
#include "../../04.Component/2D/SpriteRenderer.h"
#include "../../06.Ui/Image.h"
#include "../../06.Ui/Text.h"
#include "97.Engin/Resource/Sprite.h"


// 무조건 플레이어 생성된 이후 만들기
EquipmentSelectSlotUi::EquipmentSelectSlotUi(Equipment* eq)
{
	SetSprite(RESOURCE->Get<Sprite>(L"ItemMune"), BS_Default);
	SetSprite(RESOURCE->Get<Sprite>(L"ItemMenuSelect"), BS_Pressed);

	SetLayer(LAYER_UI);
	SetKey(L"EquipmentSelectSlotUi");

	_eq = eq;

	{
		_icon = new Image();

		Button::SetOnClick([this]()
			{
				OnClicked();
			});

		_icon->GetTransform()->SetParent(this->GetTransform());
		//GetTransform()->AddChild(_icon->GetTransform());

		_icon->GetTransform()->SetLocalPosition({ -170.f,0.f,0.f });
	}
	{
		_desc = new Image();

		_desc->GetTransform()->SetParent(this->GetTransform());
		//GetTransform()->AddChild(_desc->GetTransform());

		_desc->GetTransform()->SetLocalPosition({ 15.f,-10.f,0.f });

	}

	//_iconFrame = new Image();
	//_iconFrame->SetLayer(LAYER_UI);
	
	SetSlot();
}

EquipmentSelectSlotUi::~EquipmentSelectSlotUi()
{
	Clear();
}

void EquipmentSelectSlotUi::Init()
{
	Super::Init();

	SCENE->GetCurrentScene()->AddObject(_desc);
	SCENE->GetCurrentScene()->AddObject(_icon);
	
}

void EquipmentSelectSlotUi::Update()
{
	Super::Update();
	
	
}

//void EquipmentSelectSlotUi::Render(HDC hdc)
//{
//	Super::Render(hdc);
//	
//	//_iconFrame->Render(hdc);
//	
//	if (_eq)
//	{
//		int32 level = _eq->GetLevel();
//		if (EQUIPMENT->HasEquipment(_eq->GetName()))
//			level += 1;
//
//		const auto& effects = _eq->GetLevelEffects();
//		auto it = effects.find(level);
//
//		if (it != effects.end())
//		{
//			for (const auto& eff : it->second)
//			{
//				//if (eff._desc.empty())
//				//	cout << "[DEBUG]텅 비어있는 있네~ 정신나갈거 같네" << endl;
//				
//				//std::wcout.imbue(std::locale(""));
//				//wcout << L"[효과 설명]: " << eff._desc << endl;
//				//cout << "길이: " << eff._desc.length() << endl;
//
//				Utils::DrawTextFont(
//					hdc,
//					{ _pos.x - 120, _pos.y - 15},	// 좌표
//					eff._desc,							// 내용
//					18,								// 글자 크기
//					RGB(255, 255, 255),				// 색상
//					L"맑은 고딕",					// 폰트
//					310, 68);						// 가로, 세로
//
//			}
//		}
//	}
//
//	_icon->Render(hdc);
//}

void EquipmentSelectSlotUi::SetEquipment(Equipment* eq)
{
	if (eq == nullptr)
		return;

	_eq = eq;
	SetSlot();
}

void EquipmentSelectSlotUi::SetSlot()
{
	if (_eq == nullptr)
		return;

	Sprite* sprite = RESOURCE->Get<Sprite>(_eq->GetName());
	_icon->SetSprite(sprite);

	int32 level = _eq->GetLevel();
	if (EQUIPMENT->HasEquipment(_eq->GetName()))
		level += 1;
	
	const auto& effects = _eq->GetLevelEffects();
	auto it = effects.find(level);	

	wstring key = format(L"{}_{}", _eq->GetName(), level);

	_desc->SetSprite(RESOURCE->Get<Sprite>(key));

	

	//_icon->GetSpriteRenderer()->SetSprite(sprite);
	//_icon->SetSize({ (float)sprite->GetSize().x, (float)sprite->GetSize().y });
	//_icon->SetPos({ _pos.x,_pos.y});
}

void EquipmentSelectSlotUi::Activity()
{
	_icon->SetIsActivity(true);
}

void EquipmentSelectSlotUi::SetIsActivity(bool isActivity)
{
	_isActivity = isActivity;

	_icon->SetIsActivity(isActivity);
	_desc->SetIsActivity(isActivity);
}

void EquipmentSelectSlotUi::OnClicked()
{
	if (_eq && _onClick)
		_onClick(_eq);
}

void EquipmentSelectSlotUi::Clear()
{
	if (_icon)
		_icon = nullptr;

	if (_iconFrame)
		_iconFrame = nullptr;
	
	if (_eq)
		_eq = nullptr;
}
