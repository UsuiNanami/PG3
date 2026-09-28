#include "ClearScene.h"
#include <Novice.h>

ClearScene::ClearScene() {
	graphHandleScene3_ = Novice::LoadTexture("./Resources/ALbackground.png");
	graphHandleALgameclear_ = Novice::LoadTexture("./Resources/ALgameover.png");
	graphHandleALgameover_ = Novice::LoadTexture("./Resources/ALgameclear.png");
}

void ClearScene::Init() {}

void ClearScene::Update() {
	if (!inputManager_->GetPreKeys()[DIK_RETURN] && inputManager_->GetKeys()[DIK_RETURN]) {
		sceneNo = TITLE;
	}
}

void ClearScene::Draw() {
	Novice::DrawSprite(0, 0, graphHandleScene3_, 1.0f, 1.0f, 0, WHITE);
	Novice::DrawSprite(0, 0, graphHandleALgameclear_, 1.0f, 1.0f, 0, WHITE);
	// Novice::DrawSprite(0, 0, graphHandleALgameover_, 1.0f, 1.0f, 0, WHITE);
}