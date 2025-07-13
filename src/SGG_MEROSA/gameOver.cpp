#include "gameOver.h"
#include <sgg/graphics.h>
#include "util.h"

void gameOver::update(float dt) {

	
		
	
}

void gameOver::draw() {

	float w = m_state->getCanvasWidth();
	float h = m_state->getCanvasHeight();

	float offset_x = m_state->m_global_offset_x/2.0f  + w / 2.0f;
	float offset_y = m_state->m_global_offset_y/2.0f + h / 2.0f;

	//draw background
	if (m_state->lose) {
		graphics::drawRect(3.0f, 3.0f, 6.0f, 6.0f, m_brush_over_lose);
	}
	else {
		graphics::drawRect(3.0f, 3.0f, 6.0f, 6.0f, m_brush_over_win);
	}
	

	
}

void gameOver::init() {


	m_brush_over_lose.outline_opacity = 0.0f;
	m_brush_over_win.outline_opacity=0.0f;
	m_brush_over_lose.texture = m_state->getFullAssetPath("lose.png");
	m_brush_over_win.texture = m_state->getFullAssetPath("win.png");
}

