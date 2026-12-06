#pragma once
#include "97.Engin/Component/Component.h"

class Sprite;
class Text;

struct SpriteRenderData
{
	Sprite* sprite;
	Vec3 offset;
};


class SpriteTextRenderer : public Component
{
	using Super = Component;
public:
	SpriteTextRenderer();
	virtual ~SpriteTextRenderer() override;

	virtual void Init() override;
	virtual void Update() override;

	void SetText(Text* text) { _text = text; TransToSprite(); }
	Text* GetText() { return _text; }

	const vector<SpriteRenderData>& GetSpriteRenderData() { return _spriteRenderData; }
	const SpriteRenderData& GetSpriteRenderData(int32 index) { return _spriteRenderData[index]; }
	
	void TransToSprite();


private:
	vector<SpriteRenderData> _spriteRenderData;
	Sprite* _numberSprite[10];

private:
	vector<Sprite*> _capitalLetterSprite;
	vector<Sprite*> _smallLetterSprite;
	vector<Sprite*> _symbolSprite;

	Text* _text;
};

