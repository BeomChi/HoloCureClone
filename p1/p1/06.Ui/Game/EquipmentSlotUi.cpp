#include "pch.h"
#include "EquipmentSlotUi.h"
#include "01.Manager/ResourceManager.h"
#include "01.Manager/EquipmentManager.h"
#include "01.Manager/SceneManager.h"
#include "02.Scene/Scene.h"
#include "03.Object/Item/Equipment/Equipment.h"
#include "06.Ui/Image.h"
#include "97.Engin/Resource/Sprite.h"


// 무조건 플레이어 생성된 이후 만들기
EquipmentSlotUi::EquipmentSlotUi()
{
	
}

EquipmentSlotUi::~EquipmentSlotUi()
{
	_levelImage = nullptr;

	_numberImage = nullptr;


	if (_eq != nullptr)
	{
		_eq = nullptr; // Equipment 객체는 소유권이 없으므로 삭제하지 않고 nullptr로 설정
	}
}

void EquipmentSlotUi::Init()
{
	Super::Init();

	
}

void EquipmentSlotUi::Update()
{
	Super::Update();
	
	
}

void EquipmentSlotUi::Render(HDC hdc)
{
	Super::Render(hdc);

	if (_levelImage != nullptr)
		_levelImage->Render(hdc);

	if (_numberImage != nullptr)
		_numberImage->Render(hdc);
}

void EquipmentSlotUi::SetEquipmentSprite(Equipment* eq)
{
	if (eq == nullptr)
		return;

	_eq = eq;

	Sprite* equipment = RESOURCE->Get<Sprite>(_eq->GetName());
	SetSprite(equipment);

	SetLayer(LAYER_UI);

	float imageY = -1 * (equipment->GetSize().y);

	if (_levelImage == nullptr)
	{
		_levelImage = new Image();
		SCENE->GetCurrentScene()->AddObject(_levelImage);
		_levelImage->SetRenderSize({ 10,10 });

		//GetTransform()->AddChild(_levelImage->GetTransform());
		_levelImage->GetTransform()->SetParent(this->GetTransform());
	}

	_levelImage->SetSprite(RESOURCE->Get<Sprite>(L"LevelTypeNormal"));
	_levelImage->GetTransform()->SetLocalPosition({ 0.f,imageY + 5.f,0.f });

	if (_numberImage == nullptr)
	{
		_numberImage = new Image();
		SCENE->GetCurrentScene()->AddObject(_numberImage);
		_numberImage->SetRenderSize({ 10,10 });

		_numberImage->GetTransform()->SetParent(this->GetTransform());
		//GetTransform()->AddChild(_numberImage->GetTransform());
	}

	//cout << "[DEBUG] EquipmentSlotUi::SetEquipmentSprite - Level: " << _eq->GetLevel() << endl;
	_numberImage->SetSprite(RESOURCE->Get<Sprite>(L"NumberTypeNormal" + to_wstring(_eq->GetLevel())));
	_numberImage->GetTransform()->SetLocalPosition({ 2.f,imageY + 5.f,0.f });
}

void EquipmentSlotUi::SetDefaultWeaponSprite()
{
	SetSprite(RESOURCE->Get<Sprite>(L"DefaultWeaponIcon"));
	//SetSize({ (float)GetSprite()->GetSize().x, (float)GetSprite()->GetSize().y });
	SetLayer(LAYER_UI);
}

void EquipmentSlotUi::SetDefaultArmorSprite()
{
	SetSprite(RESOURCE->Get<Sprite>(L"DefaultArmorIcon"));
	//SetSize({ (float)GetSprite()->GetSize().x, (float)GetSprite()->GetSize().y });
	SetLayer(LAYER_UI);

}




