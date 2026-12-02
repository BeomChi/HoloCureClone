#pragma once
#include "../Scene.h"


class GameObject;
class Panel;
class UiLayoutManager;
class Ui;

class EditScene : public Scene
{
	using Super = Scene;
public:
	EditScene();
	virtual ~EditScene() override;

	virtual void Init() override;
	virtual void Update() override;
	virtual void Render(HDC hdc) override;

	bool InSideObject(GameObject* obj);
	bool InSideObject(Ui* ui);
	void SelectObject();
	void MoveSelectedObject();

	bool SaveScene(const wstring& filePath);

private:
	GameObject* _selectedObject = nullptr;
	Panel* _panel = nullptr;
	Panel* _panel2 = nullptr;
	Panel* _panel3 = nullptr;

	bool _isDragging = false;
	Vec3 _dragOffset = {};
	UiLayoutManager* _uiLayoutManager;
};

