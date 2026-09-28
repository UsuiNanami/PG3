#include "InputManager.h"
#include <Novice.h>
#include <cstring> 

void InputManager::Update() {
	// 前のフレームの状態を保存してから
	memcpy(preKeys_, keys_, 256);
	// 今のフレームの状態を取得
	Novice::GetHitKeyStateAll(keys_);
}