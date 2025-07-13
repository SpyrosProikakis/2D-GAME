#include "enemy.h"
#include "util.h"
#include <cmath>


void Enemy::update(float dt)
{
	float delta_time = dt / 1000.0f;

	if (m_pos_x <= borderL) {
		c = 0;
	}
	if (m_pos_x >= borderR) {
		c = 1;
	}
	m_pos_x = m_pos_x + (pow((-1), c)) * delta_time;


	GameObject::update(dt);

}

void Enemy::draw()
{
	
	graphics::drawRect(m_pos_x+ m_state->m_global_offset_x, m_pos_y+ m_state->m_global_offset_y, 1.5f, 1.5f, m_brush_enemy);

	if (m_state->m_debugging)
		debugDraw();
}

void Enemy::init()
{
	
	SETCOLOR(m_brush_enemy.fill_color, 0.0f, 1.96f, 2.0f);
	m_brush_enemy.texture= m_state->getFullAssetPath("alien2.png");
	m_brush_enemy.fill_opacity = 1.0f;
	m_brush_enemy.outline_opacity = 0.0f;


	// Adjust width for finer collision detection
	m_width = 0.5f;
	m_height = 0.5f;
}

void Enemy::debugDraw()
{
	graphics::Brush debug_brush;
	SETCOLOR(debug_brush.fill_color, 1, 0.3f, 0);
	SETCOLOR(debug_brush.outline_color, 1, 0.1f, 0);
	debug_brush.fill_opacity = 0.1f;
	debug_brush.outline_opacity = 1.0f;
	graphics::drawRect(m_pos_x + m_state->m_global_offset_x, m_pos_y + m_state->m_global_offset_y, m_width, m_height, debug_brush);

	char s[20];
	sprintf_s(s, "(%5.2f, %5.2f)", m_pos_x , m_pos_y);
	SETCOLOR(debug_brush.fill_color, 1, 0, 0);
	debug_brush.fill_opacity = 1.0f;
	graphics::drawText(m_pos_x + m_state->m_global_offset_x - 0.4f, m_pos_y + m_state->m_global_offset_y - 0.6f, 0.15f, s, debug_brush);
}
