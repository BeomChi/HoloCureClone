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

    for (int32 i = 0; i < 26; i++)
    {
        _capitalLetterSprite.push_back( RESOURCE->Get<Sprite>(format(L"AtlasTypeWhiteCapitalLetter{}", i)));

        _smallLetterSprite.push_back(RESOURCE->Get<Sprite>(format(L"AtlasTypeWhiteSmallLetter{}", i)));
    }

    for (int32 i = 0;i < 4;i++)
    {
		_symbolSprite.push_back(RESOURCE->Get<Sprite>(format(L"AtlasSymbol{}", i)));
    }
}

void SpriteTextRenderer::Update()
{
}

void SpriteTextRenderer::TransToSprite()
{
    wstring text = _text->GetText();
    int32 length = static_cast<int32>(text.length());

    _spriteRenderData.clear();
    _spriteRenderData.resize(length);

    // 숫자, 알파벳, 기호 모두 고정 폭
    float width = _numberSprite[0]->GetSize().x;
    float startX = -(length * width) * 0.5f;

    Vec3 offset = {};

    int32 i = 0;

    for (wchar_t c : text)
    {
        Sprite* sprite = nullptr;

        // 대문자 A ~ Z
        if (c >= L'A' && c <= L'Z')
        {
            int32 index = c - L'A';
            sprite = _capitalLetterSprite[index];
        }
        // 소문자 a ~ z
        else if (c >= L'a' && c <= L'z')
        {
            int32 index = c - L'a';
            sprite = _smallLetterSprite[index];
        }
        // 숫자 0 ~ 9
        else if (c >= L'0' && c <= L'9')
        {
            int32 index = c - L'0';
            sprite = _numberSprite[index];
        }
        // 기호 및 공백
        else
        {
            switch (c)
            {
            case L':':
                sprite = _symbolSprite[0];
                break;

            case L'.':
                sprite = _symbolSprite[1];
                break;

            case L'/':
                sprite = _symbolSprite[2];
                break;

            case L' ':
                sprite = _symbolSprite[3];
                break;

            default:
                sprite = _numberSprite[1];
                break;
            }
        }

        offset.x = startX + (i * width);

        _spriteRenderData[i].sprite = sprite;
        _spriteRenderData[i].offset = offset;

        i++;
    }
}

