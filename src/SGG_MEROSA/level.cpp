#include "level.h"
#include <sgg/graphics.h>
#include "player.h"
#include "util.h"
#include "enemy.h"
#include <thread>
#include <chrono>
using namespace std::chrono_literals;

void Level::drawBlock(int i)
{
	Box& box = m_blocks[i];


	float x = box.m_pos_x + m_state->m_global_offset_x;
	float y = box.m_pos_y + m_state->m_global_offset_y;

	m_block_brush.texture = m_state->getFullAssetPath("flat_rock.png");

	graphics::drawRect(x, y, 1.8f * m_block_size, 1.8f * m_block_size, m_block_brush);

	if (m_state->m_debugging)
		graphics::drawRect(x, y, m_block_size, m_block_size, m_block_brush_debug);

}



void Level::checkCollisions()
{
	
	for (auto& block : m_blocks)
	{
		float offset = 0.0f;
		if (offset = m_state->getPlayer()->intersectDown(block))
		{
			m_state->getPlayer()->m_pos_y += offset;
			m_state->getPlayer()->m_vy = 0.0f;

			break;
		}
	}


	for (auto& block : m_blocks)
	{
		float offset = 0.0f;
		if (offset = m_state->getPlayer()->intersectSideways(block))
		{
			m_state->getPlayer()->m_pos_x += offset;

			m_state->getPlayer()->m_vx = 0.0f;
			break;
		}

	}

	if (collition(m_state->getPlayer()->m_pos_x, m_state->getPlayer()->m_pos_y, moon->m_pos_x, moon->m_pos_y)) {
		m_state->lose = false;
		m_state->game_over = true;
	}
		
	if (collition(m_state->getPlayer()->m_pos_x, m_state->getPlayer()->m_pos_y, enemy1->m_pos_x, enemy1->m_pos_y)) {
		m_state->lose = true;
		m_state->game_over = true;
		
	}

	if (collition(m_state->getPlayer()->m_pos_x, m_state->getPlayer()->m_pos_y, enemy2->m_pos_x, enemy2->m_pos_y)) {
		m_state->lose = true;
		m_state->game_over = true;
		
	}

	if ((collition(m_state->getPlayer()->m_pos_x, m_state->getPlayer()->m_pos_y, enemy3->m_pos_x, enemy3->m_pos_y))) {
		m_state->lose = true;
		m_state->game_over = true;
		
	}
	
	if (enemy4->isActive()) {

		if (collition(m_state->getPlayer()->m_pos_x, m_state->getPlayer()->m_pos_y, enemy4->m_pos_x, enemy4->m_pos_y)) {
			m_state->lose = true;
			m_state->game_over = true;
				
		}
		
	}
	
	

	
}

void Level::update(float dt)
{
	
	if (graphics::getGlobalTime() - m_state->start_time > 13000) {
		enemy4->setActive(false);
	}

	if (m_state->getPlayer()->m_pos_y > 6.0) {
		m_state->game_over = true;
		m_state->lose = true;


	}
	
	

	float delta_time = dt / 1000.0f;
	float w = m_state->getCanvasWidth();
	float h = m_state->getCanvasHeight();


	if (m_state->getPlayer()->isActive())
		m_state->getPlayer()->update(dt);


	//FOR THE ENEMY
	
	enemy1->update(dt);
	enemy2->update(dt);
	enemy3->update(dt);

	
	if (enemy4->isActive()) {
		enemy4->update(dt);
	}
	

	
	
	//for the moon
	moon->update(dt);

	checkCollisions();

	GameObject::update(dt);

	
	
}

void Level::draw()
{
	float w = m_state->getCanvasWidth();
	float h = m_state->getCanvasHeight();

	float offset_x = m_state->m_global_offset_x / 2.0f + w / 2.0f;
	float offset_y = m_state->m_global_offset_y / 2.0f + h / 2.0f;


	//draw background
	graphics::drawRect(offset_x, offset_y, 10.4f, 10.4f, m_brush_background2);
	graphics::drawRect(offset_x, offset_y - 10.4f, 10.4f, 10.4f, m_brush_background1);
	graphics::drawRect(offset_x - 10.4f, offset_y, 10.4f, 10.4f, m_brush_background2);
	graphics::drawRect(offset_x - 10.4f, offset_y - 10.4f, 10.4f, 10.4f, m_brush_background2);
	graphics::drawRect(offset_x + 10.4f, offset_y, 10.4f, 10.4f, m_brush_background2);
	graphics::drawRect(offset_x + 10.4f, offset_y - 10.4f, 10.4f, 10.4f, m_brush_background2);
	graphics::drawRect(offset_x, offset_y - 20.8f, 10.4f, 10.4f, m_brush_background2);
	graphics::drawRect(offset_x - 10.4f, offset_y - 20.8f, 10.4f, 10.4f, m_brush_background2);
	graphics::drawRect(offset_x + 10.4f, offset_y - 20.8f, 10.4f, 10.4f, m_brush_background2);

	//draw enemies

	enemy1->draw();
	enemy2->draw();
	enemy3->draw();

	if (enemy4->isActive()) {
		enemy4->draw();
	}


	//draw moon
	moon->draw();

	// draw player
	if (m_state->getPlayer()->isActive()) {
		m_state->getPlayer()->draw();

	}

	// draw blocks

	for (int i = 0; i < m_blocks.size(); i++)
	{
		drawBlock(i);
	}


}

void Level::init()
{
	// Stage 1
	for (auto p_gob : m_static_objects)
		if (p_gob) p_gob->init();

	for (auto p_gob : m_dynamic_objects)
		if (p_gob) p_gob->init();

	graphics::playMusic(m_state->getFullAssetPath("ufo_music.wav"), 0.2f);

	// initialize some collidable blocks here.
	// normally, you should build a Block class 
	// and automate the process more.
	m_blocks.push_back(Box(7 * m_block_size, 6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(6 * m_block_size, 6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(5 * m_block_size, 6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(4 * m_block_size, 6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(3 * m_block_size, 6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(2 * m_block_size, 6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(1 * m_block_size, 6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(0 * m_block_size, 6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-1 * m_block_size, 6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-2 * m_block_size, 6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-3 * m_block_size, 6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(7 * m_block_size, 5 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(2 * m_block_size, 5 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(1 * m_block_size, 5 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(0 * m_block_size, 5 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-3 * m_block_size, 5 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-3 * m_block_size, 4 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(1 * m_block_size, 4 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(7 * m_block_size, 4 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-3 * m_block_size, 3 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(4 * m_block_size, 3 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(5 * m_block_size, 3 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(6 * m_block_size, 3 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(7 * m_block_size, 3 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-3 * m_block_size, 2 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(2 * m_block_size, 1 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(1 * m_block_size, 1 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(0 * m_block_size, 1 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-1 * m_block_size, 1 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-2 * m_block_size, 1 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-3 * m_block_size, 1 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(0 * m_block_size, 0 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(1 * m_block_size, -2 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(2 * m_block_size, -3 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(3 * m_block_size, -4 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(4 * m_block_size, -5 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(8 * m_block_size, -6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(7 * m_block_size, -6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(6 * m_block_size, -6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(5 * m_block_size, -6 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(7 * m_block_size, -7 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(8 * m_block_size, -7 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(8 * m_block_size, -8 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(9 * m_block_size, -8 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(10 * m_block_size, -8 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(11 * m_block_size, -8 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(11 * m_block_size, -9 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(11 * m_block_size, -10 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(7 * m_block_size, -10 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(6 * m_block_size, -10 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(11 * m_block_size, -11 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(5 * m_block_size, -11 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(4 * m_block_size, -11 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(3 * m_block_size, -11 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(2 * m_block_size, -11 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(1 * m_block_size, -11 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(1 * m_block_size, -12 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(1 * m_block_size, -13 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(3 * m_block_size, -13 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(4 * m_block_size, -13 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(1 * m_block_size, -14 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(0 * m_block_size, -14 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-1 * m_block_size, -15 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-2 * m_block_size, -15 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-4 * m_block_size, -16 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-5 * m_block_size, -16 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-7 * m_block_size, -17 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-8 * m_block_size, -17 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-9 * m_block_size, -18 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-10 * m_block_size, -19 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-11 * m_block_size, -19 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-6 * m_block_size, -20 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-7 * m_block_size, -20 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-12 * m_block_size, -20 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-13 * m_block_size, -20 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-13 * m_block_size, -21 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-8 * m_block_size, -21 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-13 * m_block_size, -22 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-9 * m_block_size, -22 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-10 * m_block_size, -22 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-13 * m_block_size, -23 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-7 * m_block_size, -23 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-6 * m_block_size, -24 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-5 * m_block_size, -25 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-4 * m_block_size, -25 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-3 * m_block_size, -25 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-2 * m_block_size, -25 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-1 * m_block_size, -25 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-0 * m_block_size, -25 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(1 * m_block_size, -25 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(2 * m_block_size, -25 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(3 * m_block_size, -25 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(3 * m_block_size, -26 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(3 * m_block_size, -27 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(2 * m_block_size, -27 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(1 * m_block_size, -27 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(0 * m_block_size, -27 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-1 * m_block_size, -27 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-2 * m_block_size, -27 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-4 * m_block_size, -27 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-5 * m_block_size, -27 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(3 * m_block_size, -28 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-6 * m_block_size, -28 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-7 * m_block_size, -28 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-8 * m_block_size, -28 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-9 * m_block_size, -28 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-10 * m_block_size, -28 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-11 * m_block_size, -28 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-12 * m_block_size, -28 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-13 * m_block_size, -28 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(3 * m_block_size, -29 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-13 * m_block_size, -29 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-13 * m_block_size, -30 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-12 * m_block_size, -30 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-11 * m_block_size, -30 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-10 * m_block_size, -30 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-9 * m_block_size, -30 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(3 * m_block_size, -30 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-6 * m_block_size, -32 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-5 * m_block_size, -32 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-4 * m_block_size, -32 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-2 * m_block_size, -33 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(-1 * m_block_size, -33 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(1 * m_block_size, -34 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(2 * m_block_size, -34 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(3 * m_block_size, -34 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(4 * m_block_size, -34 * m_block_size, 1 * m_block_size, 1 * m_block_size));
	m_blocks.push_back(Box(5 * m_block_size, -34 * m_block_size, 1 * m_block_size, 1 * m_block_size));

	
	m_block_brush.outline_opacity = 0.0f;
	m_block_brush_debug.fill_opacity = 0.1f;
	SETCOLOR(m_block_brush_debug.fill_color, 0.1f, 1.0f, 0.1f);
	SETCOLOR(m_block_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);

	enemy1 = new Enemy("enemy1", -3.0f, -26.0f, -5.0f, 1.5f);
	enemy1->init();
	enemy2 = new Enemy("enemy2", -12.0f, -29.0f, -11.5f, 3.5f);
	enemy2->init();
	enemy3 = new Enemy("enemy3", 3.5f, -29.0f, -11.5f, 3.5f);
	enemy3->init();
	
	enemy4 = new Enemy("enemy4", 4.0f, 2.0f, 4.0f, 7.0f);
	enemy4->init();
	
	
	moon = new Moon("moon");
	moon->init();
	
}

Level::Level(const std::string& name)
	: GameObject(name)
{
	m_brush_background1.outline_opacity = 0.0f;
	m_brush_background1.texture = m_state->getFullAssetPath("background1.png");
	m_brush_background2.outline_opacity = 0.0f;
	m_brush_background2.texture = m_state->getFullAssetPath("background2.png");

}

Level::~Level()
{
	for (auto p_go : m_static_objects)
		delete p_go;
	for (auto p_go : m_dynamic_objects)
		delete p_go;
}