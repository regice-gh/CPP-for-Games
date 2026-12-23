#include "raylib.h"
#include "raymath.h"

#include <iostream>
#include <vector>

struct Asteroid {
	//position of asteroid
	Vector2 position = { 0,0 };

	//speed of asteroid
	float speed{ static_cast<float>(GetRandomValue(100, 400)) };

	//size of asteroid
	int size{ GetRandomValue(10, 100) };

	//use for asteroids to stay inside the screen
	int left_top_edge_limit{ 0 + size };
	int right_edge_limit{ 800 - size };
	int down_edge_limit{ 640 - size };

	//makes the asteroid move down
	void move() {
		position.y += GetFrameTime() * speed;
	}
	//calculate position
	Vector2 calculate_pos(int size) {
		return { static_cast<float>(GetRandomValue(left_top_edge_limit, right_edge_limit)), static_cast<float>(0 - size) };
	}
	//prints out all of the asteroid information
	void debug_print() {
		std::cout << "position x: " << position.x << std::endl;
		std::cout << "position y: " << position.y << std::endl;
		std::cout << "size: " << size << std::endl;
		std::cout << "speed: " << speed << std::endl;
	}
};

int main() {
	//open window 
	const int SCREENWIDTH{ 800 };
	const int SCREENHEIGTH{ 640 };
	const int SCREEN_MIN_HEIGHT{ 0 };
	const int SCREEN_MIN_WIDTH{ 0 };

	InitWindow(SCREENWIDTH, SCREENHEIGTH, "Asteroid dodger");

	//initiate player
	Vector2 playerPos = { (float)SCREENWIDTH / 2, (float)SCREENHEIGTH * 0.9 };
	const float PLAYER_SPEED = 350.0f;
	const int PLAYER_SIZE{ 50 };

	//limit the player can reach, to not go offscreen
	const int RIGHT_EDGE_LIMIT{ 750 };
	const int LEFT_EDGE_LIMIT{ 50 };

	//list of asteroids
	std::vector<Asteroid> asteroids{};
	for (int i = 0; i < 5; ++i) {
		//use struct to initialize asteroids
		Asteroid asteroid{};
		asteroid.position = asteroid.calculate_pos(asteroid.size);
		//asteroid.debug_print();
		asteroids.push_back(asteroid);
	}


	bool player_is_death = false;
	SetTargetFPS(60);
	float worst_frame{ 0 };

	//main loop
	while (!WindowShouldClose()) {
		//- update player
		if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) playerPos.x += GetFrameTime() * PLAYER_SPEED;
		if (playerPos.x > RIGHT_EDGE_LIMIT) playerPos.x = RIGHT_EDGE_LIMIT;
		if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) playerPos.x -= GetFrameTime() * PLAYER_SPEED;
		if (playerPos.x < LEFT_EDGE_LIMIT) playerPos.x = LEFT_EDGE_LIMIT;

		//update asteroids
		for (auto& asteroid : asteroids)
		{
			asteroid.move();
			if (asteroid.position.y > (SCREENHEIGTH + asteroid.size)) {
				asteroid.size = GetRandomValue(10, 100);
				asteroid.position = asteroid.calculate_pos(asteroid.size);
				asteroid.speed = static_cast<float>(GetRandomValue(100, 400));
				//asteroid.debug_print();
			}

			//collision check
			//change to size of asteroid
			if (!player_is_death) {
				if (Vector2Distance(playerPos, asteroid.position) < asteroid.size + PLAYER_SIZE) {
					std::cout << "you got touched!!!!!!";
					player_is_death = true;
				}
			}

		}

		float dt = GetFrameTime();
		if (dt > worst_frame) worst_frame = dt;
		if (dt > 0.033)// slower than ~30fps
			TraceLog(LOG_WARNING, "Slow frame: %.2f ms", dt * 1000.0f);
		if (IsKeyPressed(KEY_F)) worst_frame = 0;


		//draw player & asteroids
		BeginDrawing();
		ClearBackground(BLACK);
		if (!player_is_death) DrawCircleV(playerPos, PLAYER_SIZE, DARKGRAY);
		else DrawCircleV(playerPos, PLAYER_SIZE, RED);
		for (auto& asteroid : asteroids) DrawCircleV(asteroid.position, asteroid.size, LIGHTGRAY);
		DrawText(TextFormat("Frame: %.2f ms", dt * 1000.0f), 10, 10, 20, WHITE);
		DrawText(TextFormat("Frame: %.2f ms", worst_frame * 1000.0f), 10, 30, 20, WHITE);
		EndDrawing();
	}


	//close window
	CloseWindow();

	return 0;
}