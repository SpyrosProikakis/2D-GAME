#pragma once
#include "gameobject.h"
#include <sgg/graphics.h>
#include "box.h"

class Moon : public Box, public GameObject {


	graphics::Brush m_brush_moon;
	

public:
	void update(float dt) override;
	void draw() override;
	void init() override;
	Moon(std::string name) : GameObject(name) {}


protected:
	void debugDraw();

};