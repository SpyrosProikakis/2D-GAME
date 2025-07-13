#pragma once
#include <sgg/graphics.h>
#include "gameobject.h"

class gameOver : public GameObject {

	graphics::Brush m_brush_over_lose;
	graphics::Brush m_brush_over_win;


public:
	void update(float dt) override;
	void draw() override;
	void init() override;
	gameOver(const std::string& name = "gameOver") : GameObject(name) {};
};