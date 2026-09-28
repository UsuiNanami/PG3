#pragma once
#include "Vector2.h"

class Player
{
public:
	void Init();
	void Update();
	void Draw();

	// メンバ関数 移動用
	void MoveUp();  
	void MoveDown();
	void MoveRight();
	void MoveLeft();

	// ゲッター
	Vector2 GetPos() const {
		return pos_;
	}

private:
	Vector2 pos_;        // 現在の位置
	float speed_;        // 最大速度や加速度の係数など
	int explosionTimer_; // 爆発タイマー
	int shootCoolTime_;
	bool isAlive_;        // 生存フラグ
	bool isExplosion_;    // 自機爆発中フラグ

};

