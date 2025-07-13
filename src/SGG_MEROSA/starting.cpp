#include "starting.h"
#include <sgg/graphics.h>
#include "util.h"




void Starting::update(float dt) {

	
		

}

void Starting::draw() {

	float w = m_state->getCanvasWidth();
	float h = m_state->getCanvasHeight();

	float offset_x = m_state->m_global_offset_x / 2.0f + w / 2.0f;
	float offset_y = m_state->m_global_offset_y / 2.0f + h / 2.0f;


	//draw background
	graphics::drawRect(offset_x+1.0f, offset_y+1.0f, 6.0f, 6.0f, m_brush_start);

	

	
}

void Starting::init() {

	m_brush_start.outline_opacity = 0.0f;
	m_brush_start.texture= m_state->getFullAssetPath("start.png");
}

