#pragma once
#include "IScene.h"
class TitleScene : public IScene {
public:
	void Init() override;
	void Update() override;
	void Draw() override;
	TitleScene();

private:
	// SCENE_TITLE 背景画像
	int graphHandleScene1_;
	// 数字フォントの読み込み
	int numbersArray_[11];
	// 文字フォント読み込み
	int characterArray_[9];
};
