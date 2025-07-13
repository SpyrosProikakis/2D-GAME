#pragma once
#include "gameobject.h"
#include <sgg/graphics.h>
#include "box.h"

class Enemy : public Box, public GameObject
{

	graphics::Brush m_brush_enemy;

	int c = 1;
	float borderL;
	float borderR;


public:
	void update(float dt) override;
	void draw() override;
	void init() override;
	float getX() { return m_pos_x; };
	float getY() { return m_pos_y; };
	graphics::Brush getBrush() { return m_brush_enemy; };
	Enemy(std::string name, float pos_x, float pos_y,float border1,float border2) : GameObject(name),borderL(border1),borderR(border2){
		m_pos_x = pos_x;
		m_pos_y = pos_y;
	}



protected:
	void debugDraw();

};