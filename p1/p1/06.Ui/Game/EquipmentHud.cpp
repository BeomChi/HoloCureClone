#include "pch.h"
#include "EquipmentHud.h"
#include "../../01.Manager/ResourceManager.h"
#include "../../01.Manager/GameManager.h"
#include "../../01.Manager/EquipmentManager.h"
#include "../../03.Object/Entity/Player/Player.h"
#include "../../06.Ui/Image.h"
#include "../../06.Ui/Game/HpBar.h"
#include "../../06.Ui/Game/EquipmentSlotUi.h"
#include "97.Engin/Resource/Sprite.h"
#include "04.Component/2D/SpriteRenderer.h"

// 무조건 플레이어 생성된 이후 만들기
EquipmentHud::EquipmentHud()
{
	
}

EquipmentHud::~EquipmentHud()
{
	for (size_t j = 0; j < 2; j++)
	{
		// 메모리 소유권은 _panel에 있어서,_slot에 있는 건 삭제하지 않고 그냥 clear만 호출
		//for (EquipmentSlotUi* slot : _slot[j])
		{
			//SAFE_DELETE(slot);
		}
		_slot[j].clear();
	}
	cout << "[DEBUG] EquipmentHud 소멸자 호출. 슬롯 메모리 해제 완료." << endl;
}

void EquipmentHud::Init()
{
	Super::Init();

	for (int j = 0; j < 2; j++)
	{
		for (int i = 0; i < 6; ++i)
		{
			auto* slot = new EquipmentSlotUi();
			slot->GetTransform()->SetPosition({ 68.f + (23.f * i), 47.f + (28.f * j),0 });
			slot->SetKey(format(L"slot{0}{1}", j, i));

			SpriteRenderer* renderer = new SpriteRenderer();
			slot->AddComponent(renderer);

			AddPanel(slot);
			_slot[j].push_back(slot);
		}
	}
	RefreshSlots();

	AddCurrentScenePanselList();
}

void EquipmentHud::Update()
{
	Super::Update();
	
	
}

void EquipmentHud::Render(HDC hdc)
{
	Super::Render(hdc);
	
	
}

void EquipmentHud::RefreshSlots()
{

	for (size_t j = 0; j < 2; j++)
	{
		const auto& equips = EQUIPMENT->GetGameObjects(j);
		for (size_t i = 0; i < _slot[j].size(); i++)
		{
			if (i < equips.size())
				_slot[j][i]->SetEquipmentSprite(equips[i]);  // 아이콘 + Lv
			else
			{
				if (j == Equip::Weapon)
					_slot[j][i]->SetDefaultWeaponSprite();                 // 빈 칸
				else if (j == Equip::Armor)
					_slot[j][i]->SetDefaultArmorSprite();                  // 빈 칸
			}
				
		}
	}
}



