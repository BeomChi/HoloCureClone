#pragma once
#include "Collider.h"

class BoxCollider :    public Collider
{
	using Super = Collider;
public:
	BoxCollider();
	virtual ~BoxCollider() override;

	virtual void Init() override;
	virtual void Update() override;
	//virtual void Render(HDC hdc) override;

	virtual bool CheckCollision(Collider* other);

	virtual Vec3 GetSize() override { return _size; }
	virtual void SetSize(Vec3 size) override { _size = size; }

private:
	Vec3 _size = {};
};

