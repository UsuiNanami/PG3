#pragma once
#include "GameObjects.h"
#include "IScene.h"
#include "Player.h"
#include "InputHandler.h"

class StageScene : public IScene {
public:
	void Init() override;
	void Update() override;
	void Draw() override;
	StageScene();

	// デストラクタ
	~StageScene();

private:
	// SCENE_PLAY 背景画像を2枚読み込み
	float movePosY_[2] = {-720.0f, 0.0f};
	float moveSpeed_ = 3.0f;

	int graphHandleScene_[2];

	// 自機
	int graphHandlePlayer_;
	
	InputHandler* inputHandler_ = nullptr;
	ICommand* iCommand_ = nullptr;

	// 自機の爆発
	int graphHandlePlayerExplode_;

	// 弾
	int graphHandleBullet_;

	// 爆発
	int graphHandleExplode_;

	// 通常敵（ENEMY_NORMAL）画像（5枚）
	int enemyNormalImgs_[5];

	// レア敵（ENEMY_RARE）画像（5枚）
	int enemyRareImgs_[5];

	// スナップ敵（ENEMY_SNAP）画像（5枚）
	int enemySnapImgs_[5];

	// 敵の弾の画像
	int enemyBulletHandle_;

	// サウンドの読み込み
	// BGM
	int playBgmHandle_;

	// 攻撃 	
	int bulletHandle_;

	// 敵が消滅
	int enemyExplodeHandle_;

	// 自機が消滅
	int playerExplodeHandle_;

	// 数字フォントの読み込み
	int numbersArray_[11];

	// 自機
	Player player_;

	// 弾
	Bullet bullet_;

	// 敵
	Enemy enemies_[kEnemyMax];

	// スコア
	int score_;

};
