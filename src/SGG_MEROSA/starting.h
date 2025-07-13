#pragma once
#include <sgg/graphics.h>
#include "gameobject.h"

class Starting : public GameObject {

	graphics::Brush m_brush_start;
	


public:
	
	void update(float dt) override;
	void draw() override;
	void init() override;
	Starting(const std::string& name = "starting") : GameObject(name) {};
};