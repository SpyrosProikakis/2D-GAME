#pragma once
#include <string>
#include "sgg/graphics.h"

class GameState
{
private:
	static GameState* m_unique_instance;

	const std::string m_asset_path = "assets\\";
	
	const float m_canvas_width = 6.0f;
	const float m_canvas_height = 6.0f;
	class gameOver* m_over= 0;
	class Level* m_current_level = 0;
	class Player* m_player = 0;
	class Starting* m_start = 0;


	GameState();

public:
	float m_global_offset_x = 0.0f;
	float m_global_offset_y = 0.0f;
	bool game_over = false;
	bool lose = false;
	bool start = true;
	float start_time = graphics::getGlobalTime();
	bool m_debugging = false;

public:
	~GameState();
	static GameState* getInstance();

	bool init();
	void draw();
	void update(float dt);

	std::string getFullAssetPath(const std::string& asset);
	std::string getAssetDir();


	float getCanvasWidth() { return m_canvas_width; }
	float getCanvasHeight() { return m_canvas_height; }

	class Player* getPlayer() { return m_player; }
};