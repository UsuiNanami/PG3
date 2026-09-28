#pragma once
#include "InputManager.h"

enum SCENE { 
	TITLE,
	STAGE,
	CLEAR 
};

class IScene {
protected:
	static int sceneNo;
	static InputManager* inputManager_;

public:
	// 抽象クラスなので純粋仮想関数
	virtual void Init() = 0;
	virtual void Update() = 0;
	virtual void Draw() = 0;
	virtual ~IScene();

	// シーン番号のゲッター (こいつだけ純粋仮想関数ではない)
	int GetSceneNo();

	static void SetInputManager(InputManager* inputManager) { inputManager_ = inputManager; }
};
