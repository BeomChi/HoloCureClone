#include "pch.h"
#include "PlayerHudPanel.h"
#include "../../01.Manager/ResourceManager.h"
#include "../../01.Manager/GameManager.h"
#include "../../01.Manager/StageManager.h"
#include "../../03.Object/Entity/Player/Player.h"
#include "../../04.Component/2D/SpriteRenderer.h"
#include "../../06.Ui/Image.h"
#include "../../06.Ui/Game/HpBar.h"
#include "../../06.Ui/Text.h"
#include "97.Engin/Resource/Sprite.h"
#include "97.Engin/Component/Renderer/SpriteTextRenderer.h"



// 무조건 플레이어 생성된 이후 만들긴
PlayerHudPanel::PlayerHudPanel()
{
	cout << "[DEBUG] PlayerHudPanel 생성됨" << endl;

	// Ui 매니저 만들면 거기서 가져오는 걸로
	// 초반에 ui 기본값 세팅할 때 플레이어 정보가 필요하기 때문에, 플레이어가 생성된 이후에 PlayerHudPanel이 생성되어야 함
	auto _info = GAMEMANAGER->GetPlayer()->GetInfo();
	{
		// 밑 이미지
		HpBar* hpBar = new HpBar();

		SpriteRenderer* renderer = new SpriteRenderer();
		hpBar->AddComponent(renderer);
		hpBar->GetSpriteRenderer()->SetSprite(RESOURCE->Get<Sprite>(L"PlayerHpBarRed"));
		hpBar->SetRenderSize(renderer->GetSprite()->GetSize());

		//hpBar->SetBarLength((float)renderer->GetSprite()->GetSize().x);
		hpBar->SetKey(L"hpBarBG");
		hpBar->SetLayer(LAYER_UI);


		AddPanel(hpBar);
	}
	{
		// 실제 체력바
		_hpBar = new HpBar();

		SpriteRenderer* renderer = new SpriteRenderer();
		_hpBar->AddComponent(renderer);
		_hpBar->GetSpriteRenderer()->SetSprite(RESOURCE->Get<Sprite>(L"PlayerHpBarGreen"));
		_hpBar->SetRenderSize(renderer->GetSprite()->GetSize());

		//_hpBar->SetBarLength((float)renderer->GetSprite()->GetSize().x);
		_hpBar->SetKey(L"hpBar");
		//_hpBar->SetValue((float)_info._currentHp, (float)_info._maxHp);
		_hpBar->SetLayer(LAYER_UI);


		AddPanel(_hpBar);
	}
	{
		_hpText = new Text();
		_hpText->GetTransform()->SetPosition({ 0.f,-100.f,0.f });
		_hpText->SetFontSize(16);
		_hpText->SetText(format(L"{0}/{1}", _info._currentHp, _info._maxHp));
		_hpText->SetKey(L"hpText");
		_hpText->GetTransform()->SetScale({ 1.f,1.f,1.f });
		_hpText->SetRenderSize({ 10,10 });

		SpriteTextRenderer* renderer = new SpriteTextRenderer();
		renderer->Init();
		_hpText->AddComponent(renderer);

		renderer->SetText(_hpText);

		_hpConn = (GAMEMANAGER->GetPlayer()->OnHpChanged += [this](float current, float max)
			{
				_hpBar->SetValue(current, max);
				_hpText->SetText(format(L"{0}/{1}", current, max));
				_hpText->GetSpriteTextRenderer()->SetText(_hpText);
			});

		AddPanel(_hpText);
	}
	{
		Image* hud = new Image();

		SpriteRenderer* renderer = new SpriteRenderer();
		hud->AddComponent(renderer);
		hud->GetSpriteRenderer()->SetSprite(RESOURCE->Get<Sprite>(L"PlayerHUD1"));
		hud->SetRenderSize(renderer->GetSprite()->GetSize());

		//hud->GetOrAddTransform()->SetPosition({(float)renderer->GetSprite()->GetSize().x * 0.5f,50 ,0});
		hud->SetKey(L"PlayerHudBG");
		hud->SetLayer(LAYER_UI);


		AddPanel(hud);
	}
	{
		Image* Icon = new Image();

		SpriteRenderer* renderer = new SpriteRenderer();
		Icon->AddComponent(renderer);

		Icon->GetSpriteRenderer()->SetSprite(RESOURCE->Get<Sprite>(L"GuraIcon"));
		Icon->SetRenderSize(renderer->GetSprite()->GetSize());

		Icon->SetKey(L"PlayerIcon");
		Icon->SetLayer(LAYER_UI);

		AddPanel(Icon);
	}
	{
		// 경험치 바 배경
		Image* ExpBarBg = new Image();

		SpriteRenderer* renderer = new SpriteRenderer();
		ExpBarBg->AddComponent(renderer);

		ExpBarBg->GetSpriteRenderer()->SetSprite(RESOURCE->Get<Sprite>(L"ExpBarBG"));
		ExpBarBg->SetRenderSize(renderer->GetSprite()->GetSize());

		ExpBarBg->GetTransform()->SetScale({ 1.248f,1.f,1.f });

		ExpBarBg->SetKey(L"expBarBG");
		ExpBarBg->SetLayer(LAYER_UI);
		AddPanel(ExpBarBg);
	}
	{
		//경험치 바 이미지
		_expBar = new HpBar();

		SpriteRenderer* renderer = new SpriteRenderer();
		_expBar->AddComponent(renderer);

		_expBar->GetSpriteRenderer()->SetSprite(RESOURCE->Get<Sprite>(L"ExpBarFull"));
		_expBar->SetRenderSize(renderer->GetSprite()->GetSize());

		_expBar->GetTransform()->SetScale({ 1.248f,1.f,1.f });
		//_expBar->SetBarLength((float)renderer->GetSprite()->GetSize().x * 1.248f);
		//_expBar->SetValue((float)_info._exp, (float)_info._maxExp);

		_expConn = 
			move(GAMEMANAGER->GetPlayer()->OnExpChanged += 
				[this](float current, float max)
			{
				_expBar->SetValue(current, max);
			});

		_expBar->SetKey(L"expBar");
		_expBar->SetLayer(LAYER_UI);

		AddPanel(_expBar);
	}
	{
		// 경험치 바 프레임
		Image* ExpBarFrame = new Image();

		SpriteRenderer* renderer = new SpriteRenderer();
		ExpBarFrame->AddComponent(renderer);

		ExpBarFrame->GetSpriteRenderer()->SetSprite(RESOURCE->Get<Sprite>(L"ExpBarFrame"));
		ExpBarFrame->SetRenderSize(renderer->GetSprite()->GetSize());

		ExpBarFrame->GetTransform()->SetScale({ 1.248f,1,1 });
		//ExpBarFrame->GetTransform()->SetPosition({ (float)renderer->GetSprite()->GetSize().x * 0.5f,(float)renderer->GetSprite()->GetSize().y * 0.5f,0.f });
		ExpBarFrame->SetKey(L"expBarFrame");
		ExpBarFrame->SetLayer(LAYER_UI);
		AddPanel(ExpBarFrame);
	}
	{
		_levelText = new Text();
		_levelText->SetText(format(L"Lv.{0}", 1));
		_levelText->GetTransform()->SetPosition({345.f,295.f,0});
		_levelText->SetFontSize(30);
		_levelText->SetRenderSize({ 10,10 });
		_levelText->GetTransform()->SetScale({ 2.f,2.f,1.f });

		SpriteTextRenderer* renderer = new SpriteTextRenderer();
		renderer->Init();
		_levelText->AddComponent(renderer);

		renderer->SetText(_levelText);

		_levelConn = move(GAMEMANAGER->GetPlayer()->OnLevelChanged += [this](int32 arg)
			{
				_levelText->SetText(format(L"Lv.{0}", arg));
				_levelText->GetSpriteTextRenderer()->SetText(_levelText);
			});

		_levelText->SetKey(L"levelText");
		_levelText->SetLayer(LAYER_UI);


		AddPanel(_levelText);
	}
	{
		Image* Coin = new Image();

		SpriteRenderer* renderer = new SpriteRenderer();
		Coin->AddComponent(renderer);
		Coin->GetSpriteRenderer()->SetSprite(RESOURCE->Get<Sprite>(L"Coin"));
		Coin->SetRenderSize(renderer->GetSprite()->GetSize());

		Coin->GetTransform()->SetScale({ 1.5f,1.5f,1 });
		Coin->GetTransform()->SetPosition({ 675.f, 50.f,0 });
		Coin->SetKey(L"coin");
		Coin->SetLayer(LAYER_UI);
		AddPanel(Coin);
	}
	{
		Image* KillCountUi = new Image();

		SpriteRenderer* renderer = new SpriteRenderer();
		KillCountUi->AddComponent(renderer);
		KillCountUi->GetSpriteRenderer()->SetSprite(RESOURCE->Get<Sprite>(L"KillCount"));
		KillCountUi->SetRenderSize(renderer->GetSprite()->GetSize());

		KillCountUi->GetTransform()->SetScale({ 1.5f,1.5f ,1});
		KillCountUi->GetTransform()->SetPosition({ 675.f, 90.f,0 });
		KillCountUi->SetKey(L"killCount");
		KillCountUi->SetLayer(LAYER_UI);
		AddPanel(KillCountUi);
	}
	{
		_killText = new Text();

		_killText->SetText(format(L"{0}", 0));
		_killText->GetTransform()->SetPosition({ 300.f,265.f,0 });
		_killText->SetFontSize(32);
		_killText->SetRenderSize({ 10,10 });

		_killText->GetTransform()->SetScale({ 2.f,2.f,2.f });

		_killText->SetKey(L"killCountText");
		_killText->SetLayer(LAYER_UI);

		SpriteTextRenderer* renderer = new SpriteTextRenderer();
		renderer->Init();
		_killText->AddComponent(renderer);

		renderer->SetText(_killText);

		_killConn = GET_SINGLE(StageManager)->OnKillCountChanged += [this](int32 arg)
			{
				_killText->SetText(format(L"Lv.{0}", arg));
				_killText->GetSpriteTextRenderer()->SetText(_killText);
			};

		AddPanel(_killText);

	}
	{
		_coinText = new Text();

		_coinText->SetText(format(L"{0}", 0));
		_coinText->GetTransform()->SetPosition({ 300.f,225.f,0 });
		_coinText->SetFontSize(32);
		_coinText->SetRenderSize({ 10,10 });

		_coinText->GetTransform()->SetScale({ 2.f,2.f,2.f });

		_coinText->SetKey(L"coinCountText");
		_coinText->SetLayer(LAYER_UI);

		SpriteTextRenderer* renderer = new SpriteTextRenderer();
		renderer->Init();
		_coinText->AddComponent(renderer);

		renderer->SetText(_coinText);

		_coinConn = (GET_SINGLE(StageManager)->OnCoinCountChanged += [this](int32 arg)
			{
				_coinText->SetText(format(L"{0}", arg));
				_coinText->GetSpriteTextRenderer()->SetText(_coinText);
			});

		AddPanel(_coinText);
	}
	{
		_stageText = new Text();
		_stageText->SetText(L"Stage 1");
		_stageText->GetTransform()->SetPosition({ 0.f,280.f,0 });
		_stageText->SetFontSize(18);
		_stageText->SetKey(L"stageText");
		_stageText->SetLayer(LAYER_UI);
		_stageText->SetRenderSize({ 10,10 });

		_stageText->GetTransform()->SetScale({ 2.f,2.f,1.f });

		SpriteTextRenderer* renderer = new SpriteTextRenderer();
		renderer->Init();
		_stageText->AddComponent(renderer);

		renderer->SetText(_stageText);

		AddPanel(_stageText);
	}
	{
		_timeText = new Text();

		_timeText->SetText(format(L"{0}:{1}", 0, 0));
		_timeText->GetTransform()->SetPosition({ 0.f,268.f,0 });
		_timeText->SetFontSize(32);
		_timeText->SetRenderSize({ 10,10 });

		_timeText->GetTransform()->SetScale({ 2.f,2.f,1.f });

		_timeText->SetKey(L"timeText");
		_timeText->SetLayer(LAYER_UI);

		SpriteTextRenderer* renderer = new SpriteTextRenderer();
		renderer->Init();
		_timeText->AddComponent(renderer);

		renderer->SetText(_timeText);

		// 지금은 임시 방편으로 이렇게 해놓고 나중에 자동으로 바뀌게끔 고민을 해보자
		_timeConn = (GET_SINGLE(StageManager)->OnTimeChanged += [this](int32 arg)
			{
				_timeText->SetText(FormatTimeMMSS(arg));
				_timeText->GetSpriteTextRenderer()->SetText(_timeText);
			});

		AddPanel(_timeText);
	}


	

	AddCurrentScenePanselList();
}

PlayerHudPanel::~PlayerHudPanel()
{
	_hpConn.Disconnect();     // 먼저 안전 해제
	_expConn.Disconnect();
	_levelConn.Disconnect();
	_killConn.Disconnect();
	_coinConn.Disconnect();
	_timeConn.Disconnect();
}

void PlayerHudPanel::Init()
{
	Super::Init();

	
}

void PlayerHudPanel::Update()
{
	Super::Update();
	
	
}

void PlayerHudPanel::Render(HDC hdc)
{
	Super::Render(hdc);
	


	/*Utils::DrawTextFont(
		hdc,
		{745.f,-5.f},
		_levelText,
		30,
		RGB(255, 255, 255),
		L"맑은 고딕",
		100, 50
	);

	Utils::DrawTextFont(
		hdc,
		{ 210.f,18.f },
		_hpText,
		16,
		RGB(255, 255, 255),
		L"맑은 고딕",
		100, 50
	);*/

	/*Utils::DrawTextFont(
		hdc,
		{ 700.f,35.f },
		_killText,
		32,
		RGB(255, 255, 255),
		L"맑은 고딕",
		100, 50
	);

	Utils::DrawTextFont(
		hdc,
		{ 700.f,75.f },
		_coinText,
		32,
		RGB(255, 255, 255),
		L"맑은 고딕",
		100, 50
	);

	Utils::DrawTextFont(
		hdc,
		{ 400.f,20.f },
		L"Stage",
		18,
		RGB(255, 255, 255),
		L"맑은 고딕",
		50, 50
	);
	Utils::DrawTextFont(
		hdc,
		{ 400.f,32.f },
		_timeText,
		32,
		RGB(255, 255, 255),
		L"맑은 고딕",
		100, 50
	);*/
	
}

wstring PlayerHudPanel::FormatTimeMMSS(int totalTime)
{
	int minutes = totalTime / 60;
	int seconds = totalTime % 60;

	return format(L"{0}:{1} ", minutes, seconds);
}



