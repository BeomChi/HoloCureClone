#pragma once
#include "Ui.h"

class Sprite;
class SpriteRenderer;

class Image : public Ui
{
	using Super = Ui;
public:
	Image();
	virtual ~Image() override;

	virtual void Init() override;
	virtual void Update() override;
	virtual void Render(HDC hdc) override;

	
	Sprite* GetSprite() { return _sprite; }

	void SetSprite(Sprite* sprite);


protected:
	Sprite* _sprite = nullptr;
	SpriteRenderer* _renderer = nullptr;

	float _sumTime = 0;
};

