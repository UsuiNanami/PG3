#include "TitleScene.h"
#include <Novice.h>
#include <string>

TitleScene::TitleScene() {
	// 背景画像
	graphHandleScene1_ = Novice::LoadTexture("./Resources/ALbackground1.png");
	// 数字フォントの読み込み
	for (int i = 0; i < 11; i++) {
		std::string path = "./Resources/ALnumbers" + std::to_string(i) + ".png";
		numbersArray_[i] = Novice::LoadTexture(path.c_str());
	}
	// 文字フォント読み込み
	for (int i = 0; i < 9; i++) {
		std::string path = "./Resources/ALfont" + std::to_string(i + 1) + ".png";
		characterArray_[i] = Novice::LoadTexture(path.c_str());
	}
}

void TitleScene::Init() {}

void TitleScene::Update() {
	if (!inputManager_->GetPreKeys()[DIK_RETURN] && inputManager_->GetKeys()[DIK_RETURN]) {
		sceneNo = STAGE;
	}
}

void TitleScene::Draw() {
	// タイトル画面の背景画像を描画
	Novice::DrawSprite(0, 0, graphHandleScene1_, 1.0f, 1.0f, 0.0f, WHITE);

	// characterArrayのフォント画像を左上に横並びで表示
	for (int i = 0; i < 9; i++) {
		Novice::DrawSprite(140 + i * 108, 170, characterArray_[i], 1.0f, 1.0f, 0.0f, WHITE);
	}

	// 10Pを描画
	Novice::DrawSprite(0, 520, numbersArray_[1], 1.0f, 1.0f, 0.0f, WHITE);
	Novice::DrawSprite(60, 520, numbersArray_[0], 1.0f, 1.0f, 0.0f, WHITE);
	Novice::DrawSprite(145, 520, numbersArray_[10], 1.0f, 1.0f, 0.0f, WHITE);

	// 30Pを描画
	Novice::DrawSprite(250, 520, numbersArray_[3], 1.0f, 1.0f, 0.0f, WHITE);
	Novice::DrawSprite(335, 520, numbersArray_[0], 1.0f, 1.0f, 0.0f, WHITE);
	Novice::DrawSprite(420, 520, numbersArray_[10], 1.0f, 1.0f, 0.0f, WHITE);

	// 50Pを描画
	Novice::DrawSprite(515, 520, numbersArray_[5], 1.0f, 1.0f, 0.0f, WHITE);
	Novice::DrawSprite(600, 520, numbersArray_[0], 1.0f, 1.0f, 0.0f, WHITE);
	Novice::DrawSprite(685, 520, numbersArray_[10], 1.0f, 1.0f, 0.0f, WHITE);
}
