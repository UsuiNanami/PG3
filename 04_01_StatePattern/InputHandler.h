#pragma once
#include "Command.h"

class InputHandler {
public:
	ICommand* HandleInput();

	void AssignMoveUpCommand2PressKeyW();
	void AssignMoveDownCommand2PressKeyS();
	void AssignMoveLeftCommand2PressKeyA();
	void AssignMoveRightCommand2PressKeyD();

	// デストラクタ
	~InputHandler();

private:
	ICommand* pressKeyW_ = nullptr;
	ICommand* pressKeyS_ = nullptr;
	ICommand* pressKeyD_ = nullptr;
	ICommand* pressKeyA_ = nullptr;
};

