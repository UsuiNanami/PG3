#include "GameManager.h"
#include <Novice.h>

const char kWindowTitle[] = "LE2B_01_ウスイ_ナナミ_PG3_ステートパターン";

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// ゲームマネージャーの生成
	std::unique_ptr<GameManager> gameManager = std::make_unique<GameManager>();

	// ゲームループ（ESCで抜けるまでここで回り続ける）
	gameManager->Run();

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}