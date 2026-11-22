#include "pch.h"
#include "GameOverHud.h"
#include "../../01.Manager/ResourceManager.h"
#include "../../01.Manager/GameManager.h"
#include "../../01.Manager/StageManager.h"
#include "../../01.Manager/SceneManager.h"
#include "../../03.Object/Entity/Player/Player.h"
#include "../../04.Component/2D/SpriteRenderer.h"
#include "../../06.Ui/Image.h"
#include "../../06.Ui/Game/HpBar.h"
#include "../../06.Ui/Button.h"
#include "../../06.Ui/Text.h"
#include "97.Engin/Resource/Sprite.h"
#include "97.Engin/Component/Renderer/SpriteTextRenderer.h"



// 무조건 플레이어 생성된 이후 만들긴
GameOverHud::GameOverHud()
{
	cout << "[DEBUG] GameOverHudPanel 생성됨" << endl;

	// 기존 좌표계에서 변경이 되어 보정하기 위한
	{
		// 이거 게임 오버 배경? 큰 틀 이미지로 바꿔야 함
		Image* hud = new Image();

		hud->SetSprite(RESOURCE->Get<Sprite>(L"SettingMenuBG"));

		hud->GetTransform()->SetPosition({ 400 , 250,0 });
		hud->SetKey(L"SettingMenuBG");
		hud->SetLayer(LAYER_UI);

		auto spriteRenderer = new SpriteRenderer();
		hud->AddComponent(spriteRenderer);
		spriteRenderer->SetSprite(hud->GetSprite());

		AddPanel(hud);
	}
	{
		Image* Icon = new Image();

		Icon->SetSprite(RESOURCE->Get<Sprite>(L"GuraIcon"));

		Icon->GetTransform()->SetPosition({ 400,  250,0 });
		Icon->SetKey(L"GuraIcon");
		Icon->SetLayer(LAYER_UI);

		auto spriteRenderer = new SpriteRenderer();
		Icon->AddComponent(spriteRenderer);
		spriteRenderer->SetSprite(Icon->GetSprite());

		AddPanel(Icon);
	}
	{
		Image* Coin = new Image();

		Coin->SetSprite(RESOURCE->Get<Sprite>(L"Coin"));

		Coin->GetTransform()->SetScale({ 1.5f,1.5f,1 });
		Coin->GetTransform()->SetPosition({ 400.f, 330.f ,0 });
		Coin->SetKey(L"Coin");
		Coin->SetLayer(LAYER_UI);

		auto spriteRenderer = new SpriteRenderer();
		Coin->AddComponent(spriteRenderer);
		spriteRenderer->SetSprite(Coin->GetSprite());

		AddPanel(Coin);
	}
	{
		Image* KillCountUi = new Image();

		KillCountUi->SetSprite(RESOURCE->Get<Sprite>(L"KillCount"));

		KillCountUi->GetTransform()->SetScale({ 1.5f,1.5f,1 });
		KillCountUi->GetTransform()->SetPosition({ 400.f, 290.f,0 });
		KillCountUi->SetKey(L"KillCount");
		KillCountUi->SetLayer(LAYER_UI);

		auto spriteRenderer = new SpriteRenderer();
		KillCountUi->AddComponent(spriteRenderer);
		spriteRenderer->SetSprite(KillCountUi->GetSprite());

		AddPanel(KillCountUi);
	}
	{
		_levelText = new Text();
		_levelText->SetText(format(L"Lv.{0}", 1));
		_levelText->SetFontSize(28);
		_levelText->GetTransform()->SetPosition({ 400.f,50.f,0 });
		_levelText->GetTransform()->SetScale({ 2.f,2.f,1.f });
		_levelText->SetKey(L"LevelText");
		_levelText->SetLayer(LAYER_UI);

		SpriteTextRenderer* renderer = new SpriteTextRenderer();
		renderer->Init();
		_levelText->AddComponent(renderer);

		renderer->SetText(_levelText);
		_levelText->SetRenderSize({ 10,10 });

		_levelConn = move(GAMEMANAGER->GetPlayer()->OnLevelChanged += [this](int32 arg)
			{
				_levelText->SetText(format(L"Lv.{0}", arg));
			});

		AddPanel(_levelText);
	}
	{
		_killText = new Text();
		_killText->SetText(format(L"{0}", 0));
		_killText->SetFontSize(28);
		_killText->GetTransform()->SetPosition({ 400.f,200.f,0 });
		_killText->GetTransform()->SetScale({ 2.f,2.f,1.f });
		_killText->SetKey(L"KillCountText");
		_killText->SetLayer(LAYER_UI);

		SpriteTextRenderer* renderer = new SpriteTextRenderer();
		renderer->Init();
		_killText->AddComponent(renderer);

		renderer->SetText(_killText);
		_killText->SetRenderSize({ 10,10 });

		_killConn = (GET_SINGLE(StageManager)->OnKillCountChanged += [this](int32 arg)
			{
				_killText->SetText(format(L"{0}", arg));
			});

		AddPanel(_killText);
	}
	{
		_coinText = new Text();
		_coinText->SetText(format(L"{0}", 0));
		_coinText->SetFontSize(28);
		_coinText->GetTransform()->SetPosition({ 400.f,100.f,0 });
		_coinText->GetTransform()->SetScale({ 2.f,2.f,1.f });
		_coinText->SetKey(L"CoinText");
		_coinText->SetLayer(LAYER_UI);

		SpriteTextRenderer* renderer = new SpriteTextRenderer();
		renderer->Init();
		_coinText->AddComponent(renderer);

		renderer->SetText(_coinText);
		_coinText->SetRenderSize({ 10,10 });

		_coinConn = (GET_SINGLE(StageManager)->OnCoinCountChanged += [this](int32 arg)
			{
				_coinText->SetText(format(L"{0}", arg));
			});

		AddPanel(_coinText);
	}
	{
		_timeText = new Text();
		_timeText->SetText(format(L"Play Time : {0}:{1}", 0, 0));
		_timeText->SetFontSize(28);
		_timeText->GetTransform()->SetPosition({ 400.f,200.f ,0 });
		_timeText->GetTransform()->SetScale({ 2.f,2.f,1.f });
		_timeText->SetKey(L"TimeText");
		_timeText->SetLayer(LAYER_UI);

		SpriteTextRenderer* renderer = new SpriteTextRenderer();
		renderer->Init();
		_timeText->AddComponent(renderer);

		renderer->SetText(_timeText);
		_timeText->SetRenderSize({ 10,10 });

		_timeConn = (GET_SINGLE(StageManager)->OnTimeChanged += [this](int32 arg)
			{
				_timeText->SetText(FormatTimeMMSS(arg));
			});

		AddPanel(_timeText);
	}
	{
		// 버튼 추가
		_titleButton = new Button();
		// 버튼 이미지랑 크기 좌표 설정 구역
		_titleButton->SetSprite(RESOURCE->Get<Sprite>(L"DefaultButton"), BS_Default);
		_titleButton->SetSprite(RESOURCE->Get<Sprite>(L"DefaultButtonPress"), BS_Pressed);

		_titleButton->GetTransform()->SetPosition({ 400,400,0 });

		_titleButton->SetKey(L"TitleButton");
		_titleButton->SetLayer(LAYER_UI);
		_titleButton->AddOnClickDelegate(SCENE, &SceneManager::GoToTitle);

		auto spriteRenderer = new SpriteRenderer();
		_titleButton->AddComponent(spriteRenderer);

		spriteRenderer->SetSprite(_titleButton->GetSprite(BS_Default));
		_titleButton->SetRenderSize(_titleButton->GetSprite(BS_Default)->GetSize());
		_titleButton->Init();

		AddPanel(_titleButton);
	}
	{
		_titleText = new Text();
		_titleText->SetText(L"Title");
		_titleText->SetFontSize(28);
		_titleText->GetTransform()->SetPosition({ 400.f,600.f,0.f });
		_titleText->GetTransform()->SetScale({ 2.f,2.f,1.f });
		_titleText->SetKey(L"TitleText");
		_titleText->SetLayer(LAYER_UI);
		_titleText->SetColor(RGB(40, 40, 40));

		SpriteTextRenderer* renderer = new SpriteTextRenderer();
		renderer->Init();
		_titleText->AddComponent(renderer);

		renderer->SetText(_titleText);

		_titleText->SetRenderSize({ 10,10 });

		AddPanel(_titleText);
	}
	{
		_ActivityConn = (GAMEMANAGER->OnGameOverHudActivity += [this](bool isActive)
			{
				this->SetIsActivity(isActive);
			});
	}

	AddCurrentScenePanselList();
}



GameOverHud::~GameOverHud()
{
	_levelConn.Disconnect();
	_killConn.Disconnect();
	_coinConn.Disconnect();
	_timeConn.Disconnect();
}

void GameOverHud::Init()
{
	Super::Init();

	
}

void GameOverHud::Update()
{
	Super::Update();
	
	
}

void GameOverHud::Render(HDC hdc)
{
	Super::Render(hdc);
	


	//Utils::DrawTextFont(
	//	hdc,
	//	{400.f,305.f},
	//	L"Lv.00",
	//	//_levelText,
	//	30,
	//	RGB(255, 255, 255),
	//	L"맑은 고딕",
	//	100, 50
	//);


	//Utils::DrawTextFont(
	//	hdc,
	//	{ 450.f,290.f },
	//	L"K.00",
	//	//_killText,
	//	32,
	//	RGB(255, 255, 255),
	//	L"맑은 고딕",
	//	100, 50
	//);

	//Utils::DrawTextFont(
	//	hdc,
	//	{ 450.f,330.f },
	//	L"C.00",
	//	//_coinText,
	//	32,
	//	RGB(255, 255, 255),
	//	L"맑은 고딕",
	//	100, 50
	//);

	//Utils::DrawTextFont(
	//	hdc,
	//	{ 400.f,20.f },
	//	L"Stage",
	//	18,
	//	RGB(255, 255, 255),
	//	L"맑은 고딕",
	//	50, 50
	//);
	//Utils::DrawTextFont(
	//	hdc,
	//	{ 400.f,32.f },
	//	L"00:00",
	//	//_timeText,
	//	32,
	//	RGB(255, 255, 255),
	//	L"맑은 고딕",
	//	100, 50
	//);
	
}

wstring GameOverHud::FormatTimeMMSS(int totalTime)
{
	int minutes = totalTime / 60;
	int seconds = totalTime % 60;

	return format(L"{0}:{1} ", minutes, seconds);
}