#include "pch.h"
#include "DevScene.h"
#include "../../01.Manager/InputManager.h"
#include "../../01.Manager/TimeManager.h"
#include "../../01.Manager/ResourceManager.h"
#include "../../01.Manager/SpawnManager.h"
#include "../../01.Manager/StageManager.h"
#include "../../01.Manager/GameManager.h"
#include "../../01.Manager/SceneManager.h"
#include "../../01.Manager/EquipmentManager.h"
#include "../../01.Manager/UiLayoutManager.h"
#include "../../03.Object/Item/Experinence/ExperinenceObject.h"
#include "../../03.Object/Entity/Player/Player.h"
#include "../../03.Object/ObjectPool/ObjectPool.h"
#include "../../03.Object/Spawner/Spawner.h"
#include "../../03.Object/Camera/CameraToTargetTracking.h"
#include "../../03.Object/Entity/Monster/Fubura.h"
#include "../../03.Object/Entity/Monster/Shubangelion.h"
#include "../../03.Object/Entity/Monster/NormalMonster.h"
#include "../../03.Object/Projectile/Laser.h"
#include "../../03.Object/Item/Equipment/Weapon/EliteLavaBucket.h"
#include "../../03.Object/Item/Equipment/Weapon/PistolShoot.h"
#include "../../03.Object/Item/Equipment/Weapon/BLBook.h"
#include "../../03.Object/Item/Equipment/Weapon/EnCurse.h"
#include "../../03.Object/Item/Equipment/Weapon/SpiderCooking.h"
#include "../../03.Object/Item/Equipment/Weapon/FanBeam.h"
#include "../../03.Object/Item/Equipment/Weapon/Bomb.h"
#include "../../03.Object/Item/Equipment/Weapon/PsychoAxe.h"
#include "../../03.Object/Item/Equipment/Weapon/Sausage.h"
#include "../../03.Object/Item/Equipment/Weapon/WamyWater.h"
#include "../../03.Object/Item/Equipment/Weapon/Trident.h"
#include "../../04.Component/2D/SpriteRenderer.h"
#include "../../04.Component/2D/AnimationComponent.h"
#include "97.Engin/Resource/Texture.h"
#include "97.Engin/Resource/Animation.h"
#include "97.Engin/Resource/Sprite.h"
#include "../../05.Resource/Sound/Sound.h"
#include "../../06.Ui/Button.h"
#include "../../06.Ui/Game/PlayerHudPanel.h"
#include "../../06.Ui/Game/EquipmentHud.h"
#include "../../06.Ui/Game/EquipmentSelectHud.h"
#include "../../06.Ui/Game/GameOverHud.h"
#include "97.Engin/Component/Camera/Camera.h"
#include "97.Engin/Component/Renderer/MeshRenderer.h"


DevScene::DevScene()
{
	
}

DevScene::~DevScene()
{
	// GAME이 nullptr이면 프로그램 종료라는 뜻이니 굳이 여기서
	// 정리 안하고 게임에서 최종 정리하는 걸로
	if (GAME != nullptr)
	{
		// 장비 효과 제거 및 리셋
		EQUIPMENT->UnEquipmentAll(_player);
	}

	SAFE_DELETE(_uiLayoutManager);
	sound->Stop();
	Clear();
}

void DevScene::Init()
{
	Super::Init();

	{
		Sprite* sprite = RESOURCE->Get<Sprite>(L"Stage01");

		GameObject* background = new GameObject();
		SpriteRenderer* renderer = new SpriteRenderer();
		renderer->SetSprite(sprite);
		background->SetLayer(LAYER_BACKGROUND);

		const Vec2 size = sprite->GetSize();

		auto meshRenderer = new MeshRenderer(SCENE->GetGraphics()->GetDevice(),
			SCENE->GetGraphics()->GetDeviceContext());

		background->AddComponent(meshRenderer);

		auto material = RESOURCE->Get<Material>(L"Default");
		meshRenderer->SetMaterial(material);
		auto mesh = RESOURCE->Get<Mesh>(L"Rectangle");
		meshRenderer->SetMesh(mesh);

		background->GetOrAddTransform()->SetScale({3,3,1});
		//background->GetOrAddTransform()->SetPosition(Vec3(size.x / 2, size.y / 2, 0));

		background->AddComponent(renderer);
		AddObject(background);
	}



	GET_SINGLE(ObjectPool)->Init();

	GET_SINGLE(SpawnManager)->Init();
	GET_SINGLE(StageManager)->StartStage();
	EQUIPMENT->Init();

	_uiLayoutManager = new UiLayoutManager();

	{
		_player = new Player();
		assert(_player != nullptr);
		_player->GetOrAddTransform()->SetPosition(Vec3(400,400,0));
		_player->Init();
		AddObject(_player);

		GAMEMANAGER->SetPlayer(_player);

	}
	{
		// 이놈은 빈 깡통으로 바꾸고 카메라 컴포넌트 넣는 걸로 변경하기
		GameObject* camera = new GameObject();
		camera->GetOrAddTransform();
		camera->AddComponent(new Camera());
		camera->GetOrAddTransform()->SetPosition(Vec3(400, 400, 0));

		camera->Init();
		AddObject(camera);

		auto cameraComp = new CameraToTargetTracking();
		camera->AddComponent(cameraComp);
		cameraComp->SetTarget(GAMEMANAGER->GetPlayer());
	}

	{
		PlayerHudPanel* hudPanel = new PlayerHudPanel();
		hudPanel->SetLayer(LAYER_UI);

		fs::path fullPath = RESOURCE->GetDataPath() / L"Ui" / L"ui_Playerlay.json";
		_uiLayoutManager->Load(fullPath.string(), hudPanel->GetPanels());
		AddObject(hudPanel);
	}
	{
		EquipmentHud* equipmentHud = new EquipmentHud();
		equipmentHud->Init();
		equipmentHud->SetLayer(LAYER_UI);
		AddObject(equipmentHud);

		fs::path fullPath = RESOURCE->GetDataPath() / L"Ui" / L"ui_Equipmentlay.json";
		_uiLayoutManager->Load(fullPath.string(), equipmentHud->GetPanels());
		EQUIPMENT->SetEquipmentHud(equipmentHud);
	}
	{
		EquipmentSelectHud* equipmentSelectHud = new EquipmentSelectHud();
		equipmentSelectHud->SetLayer(LAYER_UI);
		equipmentSelectHud->SetIsActivity(false);

		fs::path fullPath = RESOURCE->GetDataPath() / L"Ui" / L"ui_EquipmentSelectlay.json";
		_uiLayoutManager->Load(fullPath.string(), equipmentSelectHud->GetPanels());
		AddObject(equipmentSelectHud);
	}
	{
		GameOverHud* hudPanel = new GameOverHud();
		hudPanel->SetLayer(LAYER_UI);
		hudPanel->SetIsActivity(false);

		fs::path fullPath = RESOURCE->GetDataPath() / L"Ui" / L"ui_layoutGameOverlay.json";
		_uiLayoutManager->Load(fullPath.string(), hudPanel->GetPanels());
		AddObject(hudPanel);
	}

#pragma region Sound 
	{
		sound = RESOURCE->Get<Sound>(L"Stage01BGM");
		sound->Play(true);
	}

#pragma endregion
	
}

void DevScene::Update()
{
	Super::Update();

	GET_SINGLE(StageManager)->Update();
	EQUIPMENT->UpdateAll();

	if (INPUT->GetButtonDown(KeyType::Q))
	{
		GET_SINGLE(ObjectPool)->Debug();
	}

	if (INPUT->GetButtonDown(KeyType::E))
	{
		_debug = !_debug;
		GAMEMANAGER->SetDebugShow(_debug);
	}
}

void DevScene::Render(HDC hdc)
{
	Super::Render(hdc);
	// 현재 소환된 몬스터 수 확인용
	//GET_SINGLE(SpawnManager)->Render(hdc);
}

