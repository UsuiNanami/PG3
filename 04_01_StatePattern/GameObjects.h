#pragma once

// ベクトル構造体
struct Vector2 {
	float x;
	float y;
};

// 自機の構造体
typedef struct Player {
	Vector2 pos;        // 現在の位置
	float speed;        // 最大速度や加速度の係数など
	int isAlive;        // 生存フラグ
	int isExplosion;    // 自機爆発中フラグ
	int explosionTimer; // 爆発タイマー
	int shootCoolTime;
} Player;

// 弾の構造体
typedef struct Bullet {
	Vector2 pos; // 現在の位置
	float speed;
	float radius; // 半径
	int isShoot;  // 弾が発射中かどうか（true：発射中 / false：未発射）
	float width;
	float height;
} Bullet;

const int kBulletMax = 20; // 同時に存在できる弾の最大数

const int kEnemyMax = 4; // 敵の数

// 敵の構造体
typedef enum EnemyType {
	ENEMY_NORMAL, // 10p 白
	ENEMY_RARE,   // 50p　黄色
	ENEMY_SNAP,   // 30p　赤
} EnemyType;

typedef struct Enemy {
	Vector2 pos; // 現在の位置
	float speed;
	float radius;     // 半径
	int isAlive;      // 生死
	int point;        // ポイント
	int isExplosion;  // 30フレーム表示
	int respawnTimer; // リスポーン
	int explosionTimer;
	int animationFrame; // フレーム番号
	int animationTimer; // フレーム更新用タイマー
	EnemyType type;     // 種類
} Enemy;

// 敵弾の構造体
typedef struct EnemyBullet {
	Vector2 pos;
	float speed;
	float radius;
	bool isShoot;
} EnemyBullet;

// ゲーム全体の進行の構造体 
typedef struct GameData {
	int score;      // スコア
	int timer;      // 現在のタイマー
	int timeLimit;  // 制限時間
	int clearScore; // クリアに必要なスコア
	bool isClear;   // クリア判定結果
} GameData;

class GameObjects {};
