#pragma once
#include "gameobject.h"
#include <vector>
#include <list>
#include <string>
#include <sgg/graphics.h>
#include "player.h"
#include "enemy.h"
#include "moon.h"


class Level : public GameObject
{
	graphics::Brush m_brush_background1;
	graphics::Brush m_brush_background2;
	std::vector<GameObject*> m_static_objects;
	std::list<GameObject*> m_dynamic_objects;

	class Enemy* enemy1 = 0;
	class Enemy* enemy2 = 0;
	class Enemy* enemy3 = 0;
	class Enemy* enemy4 = 0;

	Moon* moon = 0;

	// add some collidable blocks
	std::vector<Box> m_blocks;
	std::vector<std::string> m_block_names;
	const float m_block_size = 1.0f;
	graphics::Brush m_block_brush;
	graphics::Brush m_block_brush_debug;


	float m_center_x = 5.0f;
	float m_center_y = 5.0f;

	// dedicated method to draw a block
	void drawBlock(int i);

	// detect collisions
	void checkCollisions();
	bool collition(float pos1_x, float pos1_y, float pos2_x, float pos2_y) {
		if (pos1_y >= pos2_y - 0.5f && pos1_y <= pos2_y + 0.5f) {
			if (pos1_x >= pos2_x - 0.5f && pos1_x <= pos2_x + 0.5f) {
				return true;
			}
		}
		return false;
	};
	

public:
	float background1_offset_y = 0;
	float background2_offset_y = -4.0f * m_state->getCanvasWidth();

	void update(float dt) override;
	void draw() override;
	void init() override;

	Level(const std::string& name = "Level0");
	~Level() override;
};