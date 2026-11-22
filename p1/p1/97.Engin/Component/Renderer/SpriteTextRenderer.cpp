#include "pch.h"
#include "SpriteTextRenderer.h"
//#include "../../05.Resource/2D/Sprite.h"
#include "01.Manager/ResourceManager.h"
#include "03.Object/GameObject.h"
#include "97.Engin/Resource/Sprite.h"
#include "06.Ui/Text.h"

SpriteTextRenderer::SpriteTextRenderer() : Super(ComponentType::SpriteTextRenderer)
{
	

}

SpriteTextRenderer::~SpriteTextRenderer()
{
}

void SpriteTextRenderer::Init()
{
	_numberSprite[0] = RESOURCE->Get<Sprite>(L"NumberTypeNormal0");
	_numberSprite[1] = RESOURCE->Get<Sprite>(L"NumberTypeNormal1");
	_numberSprite[2] = RESOURCE->Get<Sprite>(L"NumberTypeNormal2");
	_numberSprite[3] = RESOURCE->Get<Sprite>(L"NumberTypeNormal3");
	_numberSprite[4] = RESOURCE->Get<Sprite>(L"NumberTypeNormal4");
	_numberSprite[5] = RESOURCE->Get<Sprite>(L"NumberTypeNormal5");
	_numberSprite[6] = RESOURCE->Get<Sprite>(L"NumberTypeNormal6");
	_numberSprite[7] = RESOURCE->Get<Sprite>(L"NumberTypeNormal7");
	_numberSprite[8] = RESOURCE->Get<Sprite>(L"NumberTypeNormal8");
	_numberSprite[9] = RESOURCE->Get<Sprite>(L"NumberTypeNormal9");
}

void SpriteTextRenderer::Update()
{
}

void SpriteTextRenderer::TransToSprite()
{
    int32 length = _text->GetText().length();
    wstring text = _text->GetText();

    _spriteRenderData.clear();
    _spriteRenderData.resize(length);

    float width = _numberSprite[0]->GetSize().x;
    float startX = -(length * width) * 0.5f;

    Vec3 offset = {};

    int32 i = 0;

    for (wchar_t c : text)
    {
        if (c == L'/' || c < L'0' || c > L'9')
        {
            _spriteRenderData[i].sprite = _numberSprite[1];
            offset.x = startX + (i * width);
            _spriteRenderData[i].offset = offset;

            i++;
            continue;
        }

        int digit = c - L'0';
        Sprite* digitSprite = _numberSprite[digit];

        offset.x = startX + (i * width);

        _spriteRenderData[i].sprite = digitSprite;
        _spriteRenderData[i].offset = offset;

        i++;
    }
}


