#pragma once
#include "ClearScene.h"
#include "IScene.h"
#include "StageScene.h"
#include "TitleScene.h"
#include "InputManager.h"
#include <memory>

class GameManager {
private:
	std::unique_ptr<IScene> sceneArr_[3];
	std::unique_ptr<InputManager> inputManager_;

	int currentSceneNo_;
	int prevSceneNo_;


public:
	GameManager();
	~GameManager();

	int Run();
};
