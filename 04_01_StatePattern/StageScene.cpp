#include "StageScene.h"
#include <Novice.h>
#include <cmath>
#include <string>

StageScene::StageScene() {
	// SCENE_PLAY 背景画像を2枚読み込み
	// 背景画像（2枚）
	graphHandleScene_[0] = Novice::LoadTexture("./Resources/ALbackground.png");
	graphHandleScene_[1] = Novice::LoadTexture("./Resources/ALbackground.png");

	// 数字フォントの読み込み
	for (int i = 0; i < 11; i++) {
		std::string path = "./Resources/ALnumbers" + std::to_string(i) + ".png";
		numbersArray_[i] = Novice::LoadTexture(path.c_str());
	}

	// 自機
	graphHandlePlayer_ = Novice::LoadTexture("./Resources/ALplayer.png");

	// 自機の爆発
	graphHandlePlayerExplode_ = Novice::LoadTexture("./Resources/ALplayereExplode.png");

	// 弾
	graphHandleBullet_ = Novice::LoadTexture("./Resources/ALbullet.png");

	// 爆発
	graphHandleExplode_ = Novice::LoadTexture("./Resources/Explode.png");

	// 通常敵（ENEMY_NORMAL）画像（5枚）
	for (int i = 0; i < 5; i++) {
		std::string path = "./Resources/ALenemyA-export" + std::to_string(i) + ".png";
		enemyNormalImgs_[i] = Novice::LoadTexture(path.c_str());
	}

	// レア敵（ENEMY_RARE）画像（5枚）
	for (int i = 0; i < 5; i++) {
		std::string path = "./Resources/ALenemyB-export" + std::to_string(i) + ".png";
		enemyRareImgs_[i] = Novice::LoadTexture(path.c_str());
	}

	// スナップ敵（ENEMY_SNAP）画像（5枚）
	for (int i = 0; i < 5; i++) {
		std::string path = "./Resources/ALenemyC-export" + std::to_string(i) + ".png";
		enemySnapImgs_[i] = Novice::LoadTexture(path.c_str());
	}

	// 敵の弾の画像
	enemyBulletHandle_ = Novice::LoadTexture("./Resources/ALenemyballet.png");

	// サウンドの読み込み
	// BGM
	playBgmHandle_ = Novice::LoadAudio("./Resources/korogari-hamuhamu.mp3");

	// 攻撃
	bulletHandle_ = Novice::LoadAudio("./Resources/se_rifle_1.mp3");

	// 敵が消滅
	enemyExplodeHandle_ = Novice::LoadAudio("./Resources/se_byuin.mp3");

	// 自機が消滅
	playerExplodeHandle_ = Novice::LoadAudio("./Resources/se_dosun_1.mp3");
}

void StageScene::Init() {
	// 背景の初期位置
	player_.pos.x = 600.0f;
	player_.pos.y = 600.0f;
	player_.speed = 10.0f;

	// 弾の初期位置
	bullet_.speed = 15.0f;
	bullet_.radius = 8.0f;
	bullet_.isShoot = false;

	// 敵
	for (int i = 0; i < kEnemyMax; i++) {
		enemies_[i].pos.x = 200.0f + i * 280.0f;
		enemies_[i].pos.y = -64.0f - i * 150.0f; // 少しずつずらして、順番に降ってくる
		enemies_[i].speed = 3.0f;
		enemies_[i].radius = 64.0f;
		enemies_[i].isAlive = true;
	}

	// スコア
	score_ = 0;

	// 背景
	movePosY_[0] = -720.0f;
	movePosY_[1] = 0.0f;
}

void StageScene::Update() {
	// 自機の処理
	if (inputManager_->GetKeys()[DIK_W]) {
		player_.pos.y -= player_.speed;
	}

	if (inputManager_->GetKeys()[DIK_S]) {
		player_.pos.y += player_.speed;
	}

	if (inputManager_->GetKeys()[DIK_A]) {
		player_.pos.x -= player_.speed;
	}

	if (inputManager_->GetKeys()[DIK_D]) {
		player_.pos.x += player_.speed;
	}

	// 画面端制限
	if (player_.pos.x < 100.0f) {
		player_.pos.x = 100.0f;
	}
	if (player_.pos.x > 1080.0f) {
		player_.pos.x = 1080.0f;
	}
	if (player_.pos.y < 100.0f) {
		player_.pos.y = 100.0f;
	}
	if (player_.pos.y > 620.0f) {
		player_.pos.y = 620.0f;
	}

	// 弾の発射
	if (!inputManager_->GetPreKeys()[DIK_SPACE] && inputManager_->GetKeys()[DIK_SPACE] && !bullet_.isShoot) {
		bullet_.isShoot = true;
		bullet_.pos = player_.pos;
	}
	// 弾道計算
	if (bullet_.isShoot) {
		bullet_.pos.y -= bullet_.speed;

		if (bullet_.pos.y < 0.0f) {
			bullet_.isShoot = false;
		}
	}
	// 敵の移動
	for (int i = 0; i < kEnemyMax; i++) {
		enemies_[i].pos.y += enemies_[i].speed;
		if (enemies_[i].pos.y > 720.0f + enemies_[i].radius) {
			enemies_[i].pos.y = -enemies_[i].radius;
		}
	}

	// 弾と敵の当たり判定
	for (int i = 0; i < kEnemyMax; i++) {
		if (bullet_.isShoot && enemies_[i].isAlive) {
			float dx = enemies_[i].pos.x - bullet_.pos.x;
			float dy = enemies_[i].pos.y - bullet_.pos.y;
			float distance = sqrtf(dx * dx + dy * dy);

			// 当たったら
			if (distance <= bullet_.radius + enemies_[i].radius) {
				bullet_.isShoot = false;                 // 弾を消す
				enemies_[i].pos.y = -enemies_[i].radius; // 敵は上に戻る
				score_ += 10;                            // 10点

				if (score_ >= 100) { // 100点でクリア
					sceneNo = CLEAR;
				}
			}
		}
	}
	// 背景のスクロール
	movePosY_[0] += moveSpeed_;
	movePosY_[1] += moveSpeed_;
	if (movePosY_[1] >= 720.0f) {
		movePosY_[0] = -720.0f;
		movePosY_[1] = 0.0f;
	}
}

void StageScene::Draw() {
	// 背景
	Novice::DrawSprite(0, 0, graphHandleScene_[0], 1.0f, 1.0f, 0.0f, WHITE);
	// 背景（2枚を縦につなげてスクロール）
	Novice::DrawSprite(0, static_cast<int>(movePosY_[0]), graphHandleScene_[0], 1.0f, 1.0f, 0.0f, WHITE);
	Novice::DrawSprite(0, static_cast<int>(movePosY_[1]), graphHandleScene_[1], 1.0f, 1.0f, 0.0f, WHITE);
	// 自機
	Novice::DrawSprite(static_cast<int>(player_.pos.x - 25.0f), static_cast<int>(player_.pos.y - 25.0f), graphHandlePlayer_, 1.0f, 1.0f, 0.0f, WHITE);
	// 弾
	if (bullet_.isShoot) {
		Novice::DrawSprite(static_cast<int>(bullet_.pos.x - 8.0f), static_cast<int>(bullet_.pos.y - 8.0f), graphHandleBullet_, 1.0f, 1.0f, 0.0f, WHITE);
	}
	// 敵
	for (int i = 0; i < kEnemyMax; i++) {
		if (enemies_[i].isAlive) {
			Novice::DrawSprite(static_cast<int>(enemies_[i].pos.x - enemies_[i].radius), static_cast<int>(enemies_[i].pos.y - enemies_[i].radius), enemyNormalImgs_[0], 1.0f, 1.0f, 0.0f, WHITE);
		}
	}
	// スコア
	int digit[5] = {
	    score_ / 10000 % 10, score_ / 1000 % 10, score_ / 100 % 10, score_ / 10 % 10, score_ % 10,
	};
	for (int i = 0; i < 5; i++) {
		Novice::DrawSprite(1000 + i * 32, 20, numbersArray_[digit[i]], 0.5f, 0.5f, 0.0f, WHITE);
	}
	
}