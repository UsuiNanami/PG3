#pragma once
#include "IScene.h"
class ClearScene : public IScene {
public:
	void Init() override;
	void Update() override;
	void Draw() override;
	ClearScene();

private:
	// SCENE_END ゲームオーバー＆ゲームクリア
	int graphHandleScene3_;
	int graphHandleALgameclear_;
	int graphHandleALgameover_;
};
