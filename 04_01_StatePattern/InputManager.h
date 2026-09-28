#pragma once

class InputManager {
private:
	// 今のフレームのキー状態
	char keys_[256] = {};
	// 1つ前のフレームのキー状態
	char preKeys_[256] = {};

public:
	// 毎フレームの最初に呼ぶ（キー状態の更新）
	void Update();

	// ゲッター
	const char* GetKeys() const { return keys_; }
	const char* GetPreKeys() const { return preKeys_; }
};