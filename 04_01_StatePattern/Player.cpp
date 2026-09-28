#include "Player.h"
#include <Novice.h>
#include <cmath>
#include <string>

// 初期化
void Player::Init() {
	// 初期値
	pos_ = { 600.0f, 600.0f };
	speed_ = 10.0f;
}

// 更新
void Player::Update() {
	// 画面端制限
	if (pos_.x < 100.0f) {
		pos_.x = 100.0f;
	}
	if (pos_.x > 1080.0f) {
		pos_.x = 1080.0f;
	}
	if (pos_.y < 100.0f) {
		pos_.y = 100.0f;
	}
	if (pos_.y > 620.0f) {
		pos_.y = 620.0f;
	}
}

// 描画
void Player::Draw() {

}

// 上
void Player::MoveUp() {
	pos_.y -= speed_;
}

// 下
void Player::MoveDown() {
	pos_.y += speed_;
}

// 左
void Player::MoveLeft() {
	pos_.x -= speed_;
}

// 右
void Player::MoveRight() {
	pos_.x += speed_;
}
