#pragma once

class Collider;

class CollisionManager 
{
public:
	~CollisionManager();

	void Init();
	void Update();

	void AddCollider(Collider* collider);
	void RemoveCollider(Collider* collider);

	void Clear();

	const vector<Collider*>& GetColliders() { return _colliders; }

private:
	vector<Collider*> _colliders;
};

