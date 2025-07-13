#include "moon.h"
#include "util.h"


void Moon::update(float dt){


}

void Moon::draw() {

	graphics::drawRect(m_pos_x+m_state->m_global_offset_x, m_pos_y+m_state->m_global_offset_y,5.0f,5.0f, m_brush_moon);

	if (m_state->m_debugging)
		debugDraw();
}

void Moon::init() {

	m_pos_x = 4.0f;
	m_pos_y = -37.0f;
	SETCOLOR(m_brush_moon.fill_color, 1.0f, 1.0f, 1.0f);
	m_brush_moon.outline_opacity=0.0f;
	m_brush_moon.texture= m_state->getFullAssetPath("moon.png");
}

void Moon::debugDraw() {
	graphics::Brush debug_brush;
	SETCOLOR(debug_brush.fill_color, 1, 0.3f, 0);
	SETCOLOR(debug_brush.outline_color, 1, 0.1f, 0);
	debug_brush.fill_opacity = 0.1f;
	debug_brush.outline_opacity = 1.0f;
	graphics::drawRect(m_pos_x + m_state->m_global_offset_x, m_pos_y + m_state->m_global_offset_y, 5.0f, 5.0f, debug_brush);

	char s[20];
	sprintf_s(s, "(%5.2f, %5.2f)", m_pos_x, m_pos_y);
	SETCOLOR(debug_brush.fill_color, 1, 0, 0);
	debug_brush.fill_opacity = 1.0f;
	graphics::drawText(m_pos_x + m_state->m_global_offset_x - 0.4f, m_pos_y + m_state->m_global_offset_y - 0.6f, 0.15f, s, debug_brush);
}