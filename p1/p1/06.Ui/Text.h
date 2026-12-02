#pragma once
#include "Ui.h"

class SpriteTextRenderer;

class Text : public Ui
{
	using Super = Ui;
public:
	Text();
	virtual ~Text() override;

	virtual void Init() override;
	virtual void Update() override;
	//virtual void Render(HDC hdc) override;

	void SetText(const wstring& text);
	wstring GetText() const { return _text; }

	void SetFontSize(const float& fontSize);
	int32 GetFontSize() const { return _fontSize; }

	void SetColor(const COLORREF color) { _color = color; }
protected:
	wstring _text;
	SpriteTextRenderer* _renderer = nullptr;

	int32 _fontSize = 16;
	COLORREF _color = RGB(255, 255, 255);
};

