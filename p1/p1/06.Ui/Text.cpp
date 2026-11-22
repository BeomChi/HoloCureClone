#include "pch.h"
#include "Text.h"
#include "97.Engin/Component/Transform/Transform.h"
#include "01.Manager/ResourceManager.h"
#include "97.Engin/Resource/Sprite.h"

Text::Text()
{
	SetLayer(LAYER_UI);
}

Text::~Text()
{
}

void Text::Init()
{
	Super::Init();

}

void Text::Update()
{
	Super::Update();
	
	

}

void Text::SetText(const wstring& text)
{
	_text = text;
}

//void Text::Render(HDC hdc)
//{
//	float currentXSize = _size.x;
//	float nextXSize = _fontSize * _text.size() * 1.2f;
//
//	// 글자 길이가 사이즈를 넘어가면 안나오는 현상을 개선하기 위해 증설 작업
//	if (currentXSize <= nextXSize)
//		_size.x = nextXSize;
//
//
//
//	if (!_text.empty())
//	{
//		Utils::DrawTextFont(hdc, _pos, _text, _fontSize, _color, L"맑은 고딕", (int)_size.x, (int)_size.y);
//	}
//	else
//	{
//		Utils::DrawRect(hdc, _pos, _size.x, _size.y);
//	}
//}

void Text::SetFontSize(const float& fontSize)
{
	_fontSize = fontSize;
	//GetOrAddTransform()->SetScale(Vec3(fontSize * _text.size() * 1.2f, fontSize * 1.2f, 1)); // 글자 수에 따라 가로 크기 조정 (글자당 0.6배)

}

