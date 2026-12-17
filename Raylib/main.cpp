#include "raylib.h"

#include "rlgl.h"
#include "raymath.h"

typedef enum GameScreen { LOGO = 0, TITLE, GAMEPLAY, ENDING } GameScreen;

int main() {
	const int screeenWidth{ 800 };
	const int screeenHeight{ 450 };

	//open window
	InitWindow(screeenWidth, screeenHeight, "game window");

	GameScreen currentScreen = LOGO;

	Vector2 ballPosition = { (float)screeenWidth / 2, (float)screeenHeight / 2 };

	//camera
	Camera2D camera = { 0 };
	camera.zoom = 1.0f;

	int framesCounter = 0;
	SetTargetFPS(60); //Game runs 60 frames per second


	//main game loop
	while (!WindowShouldClose()) {
		//disable cursor
		if (IsKeyDown(KEY_H)) {
			if (IsCursorHidden()) ShowCursor();
			else HideCursor();
		}

		if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
			Vector2 delta = GetMouseDelta();
			delta = Vector2Scale(delta, -1.0f / camera.zoom);
			camera.target = Vector2Add(camera.target, delta);
		}

		//zoom function
		Vector2 renderscale = { (float)GetRenderWidth() / GetScreenWidth(), (float)GetRenderHeight() / GetScreenHeight() };

		float wheel = GetMouseWheelMove();
		if (wheel != 0) {
			//get world point by mouse
			Vector2 mouseWorldPos = GetScreenToWorld2D(GetMousePosition(), camera);
			//set the offset to where the mouse is, mouse is scaled to viewport space, but offset is in unscaled pixels
			camera.offset = Vector2Multiply(GetMousePosition(), renderscale);
			camera.target = mouseWorldPos;

			//zoom increment
			//uses log scaling to provide consistent zoom speed
			float scale = 0.2f * wheel;
			camera.zoom = Clamp(expf(logf(camera.zoom) + scale), 0.125f, 64.0f);
		}

		//update
		if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) ballPosition.x += 2.0f;
		if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) ballPosition.x -= 2.0f;
		if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) ballPosition.y -= 2.0f;
		if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) ballPosition.y += 2.0f;
		//drawing
		BeginDrawing();

		ClearBackground(RAYWHITE);
		BeginMode2D(camera);
		rlPushMatrix();
		rlTranslatef(0, 25 * 50, 0);
		rlRotatef(90, 1, 0, 0);
		DrawGrid(100, 50);
		rlPopMatrix();
		DrawCircleV(ballPosition, 50, MAROON);
		EndMode2D();

		DrawText("Move the ball with the assigned keys!", 190, 200, 20, LIGHTGRAY);
		
		EndDrawing();
	}



	//close window
	CloseWindow();

	return 0;
}