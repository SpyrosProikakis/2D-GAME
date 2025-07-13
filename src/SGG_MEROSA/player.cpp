#include "player.h"
#include "util.h"
#include <cmath>


void Player::update(float dt)
{
	float delta_time = dt / 1000.0f;

	movePlayer(dt);

	// update offset for other game objects
	m_state->m_global_offset_x = m_state->getCanvasWidth() / 2.0f - m_pos_x;
	m_state->m_global_offset_y = m_state->getCanvasHeight() / 2.0f - m_pos_y;


	GameObject::update(dt);

}

void Player::draw()
{


	if (m_vy==0 && graphics::getKeyState(graphics::SCANCODE_A)) {

		int sprite = (int)fmod(100.0f - m_pos_x * 4.0f, m_sprites_walking.size());
		m_brush_player.texture = m_sprites_walking[sprite];
		graphics::setScale(-1.0f, 1.0f);
		graphics::drawRect(m_state->getCanvasWidth() * 0.5f, m_state->getCanvasHeight() * 0.5f, 0.9f, 0.9f, m_brush_player);
		graphics::resetPose();
		d = 0;

	}
	if (graphics::getKeyState(graphics::SCANCODE_D)) {

		int sprite = (int)fmod(100.0f - m_pos_x * 4.0f, m_sprites_walking.size());
		m_brush_player.texture = m_sprites_walking[sprite];
		d = 1;
	}
	if (graphics::getKeyState(graphics::SCANCODE_W)) {

		m_brush_player.texture = m_state->getFullAssetPath("astronaut_jump3.png");
		d = 1;
	}

	if (m_vy == 0 && !(graphics::getKeyState(graphics::SCANCODE_A)) && !(graphics::getKeyState(graphics::SCANCODE_D))) {
		m_brush_player.texture = m_state->getFullAssetPath("astronaut1.png");
		d = 1;
	}
		

	if (m_vy != 0 && (graphics::getKeyState(graphics::SCANCODE_A))) {

		m_brush_player.texture = m_state->getFullAssetPath("astronaut_jump2.png");
		graphics::setScale(-1.0f, 1.0f);
		graphics::drawRect(m_state->getCanvasWidth() * 0.5f, m_state->getCanvasHeight() * 0.5f, 0.9f, 0.9f, m_brush_player);
		graphics::resetPose();
		d = 0;
	}

	if (m_vy!=0 && graphics::getKeyState(graphics::SCANCODE_W) && graphics::getKeyState(graphics::SCANCODE_A)) {
		m_brush_player.texture = m_state->getFullAssetPath("astronaut_jump2.png");
		graphics::setScale(-1.0f, 1.0f);
		graphics::drawRect(m_state->getCanvasWidth() * 0.5f, m_state->getCanvasHeight() * 0.5f, 0.9f, 0.9f, m_brush_player);
		graphics::resetPose();
		d = 0;
	}

	

	if (m_vy != 0 && graphics::getKeyState(graphics::SCANCODE_D)){

		m_brush_player.texture = m_state->getFullAssetPath("astronaut_jump2.png");
		d = 1;
		
	}
	

	if (d == 1) {
		graphics::drawRect(m_state->getCanvasWidth() * 0.5f, m_state->getCanvasHeight() * 0.5f, 0.9f, 0.9f, m_brush_player);
	}
	
	if (m_vy!=0 && d==0) {
		graphics::setScale(-1.0f, 1.0f);
		graphics::drawRect(m_state->getCanvasWidth() * 0.5f, m_state->getCanvasHeight() * 0.5f, 0.9f, 0.9f, m_brush_player);
		graphics::resetPose();
	}

	if (m_vy > 0.0f && m_vy <= 1.5f) {
		m_brush_player.texture = m_state->getFullAssetPath("astronaut11.png");
		graphics::drawRect(m_state->getCanvasWidth() * 0.5f, m_state->getCanvasHeight() * 0.5f, 0.9f, 0.9f, m_brush_player);
		d = 1;
	}

	
	if (m_state->m_debugging)
		debugDraw();
}

void Player::init()
{
	// stage 1
	m_pos_x = 5.0f;
	m_pos_y = 5.0f;

	m_state->m_global_offset_x = m_state->getCanvasWidth() / 2.0f - m_pos_x;
	m_state->m_global_offset_y = m_state->getCanvasHeight() / 2.0f - m_pos_y;

	m_brush_player.fill_opacity = 1.0f;
	m_brush_player.outline_opacity = 0.0f;
	m_brush_player.texture = m_state->getFullAssetPath("astronaut1.png");

	m_sprites_walking.push_back(m_state->getFullAssetPath("astronaut_walking1.png"));
	m_sprites_walking.push_back(m_state->getFullAssetPath("astronaut_walking2.png"));
	m_sprites_walking.push_back(m_state->getFullAssetPath("astronaut_walking3.png"));
	m_sprites_walking.push_back(m_state->getFullAssetPath("astronaut_walking4.png"));

	m_sprites_jump.push_back(m_state->getFullAssetPath("astronaut_jump1.png"));
	m_sprites_jump.push_back(m_state->getFullAssetPath("astronaut_jump2.png"));
	m_sprites_jump.push_back(m_state->getFullAssetPath("astronaut_jump3.png"));


	// Adjust width for finer collision detection
	m_width = 0.5f;
	m_height = 0.8f;


}

void Player::debugDraw()
{
	graphics::Brush debug_brush;
	SETCOLOR(debug_brush.fill_color, 1, 0.3f, 0);
	SETCOLOR(debug_brush.outline_color, 1, 0.1f, 0);
	debug_brush.fill_opacity = 0.1f;
	debug_brush.outline_opacity = 1.0f;
	graphics::drawRect(m_state->getCanvasWidth() * 0.5f, m_state->getCanvasHeight() * 0.5f, m_width, m_height, debug_brush);

	char s[20];
	sprintf_s(s, "(%5.2f, %5.2f)", m_pos_x, m_pos_y);
	SETCOLOR(debug_brush.fill_color, 1, 0, 0);
	debug_brush.fill_opacity = 1.0f;
	graphics::drawText(m_state->getCanvasWidth() * 0.5f - 0.4f, m_state->getCanvasHeight() * 0.5f - 0.6f, 0.15f, s, debug_brush);
}

void Player::movePlayer(float dt)
{
	float delta_time = dt / 1000.0f;

	// Stage 2 code: Acceleration-based velocity
	float move = 0.0f;
	if (graphics::getKeyState(graphics::SCANCODE_A))
		move -= 2.0f;
	if (graphics::getKeyState(graphics::SCANCODE_D))
		move = 2.0f;

	m_vx = std::min<float>(m_max_velocity, m_vx + delta_time * move * m_accel_horizontal);
	m_vx = std::max<float>(-m_max_velocity, m_vx);

	// friction
	m_vx -= 0.2f * m_vx / (0.1f + fabs(m_vx));

	// apply static friction threshold
	if (fabs(m_vx) < 0.01f)
		m_vx = 0.0f;

	// adjust horizontal position
	m_pos_x += m_vx * delta_time;

	// jump only when not in flight:
	if (m_vy == 0.0f)
		m_vy -= (graphics::getKeyState(graphics::SCANCODE_W) ? m_accel_vertical : 0.0f) * 0.02f;// not delta_time!! Burst 

	// add gravity
	m_vy += delta_time * m_gravity;

	// adjust vertical position
	m_pos_y += m_vy * delta_time;


}