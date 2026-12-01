#include "pch.h"
#include "Game.h"
#include "raylib.h"
#include "raymath.h"

#include "InputController.h"
#include "Launcher.h"
//#include "OrbitCamera.hpp" // To implement
#include "CameraManager.h"
#include "ProjectileType.h"

void Game::Run()
{
	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(800, 600, "Hello Raylib");

	CameraManager cams({ 2.0f, 1.5f, 0.0f }, 12.0f, 90.0f);
	Camera3D* camerastar = cams.getCamerastar();

	Launcher launcher;
	InputController input;

	std::vector<std::unique_ptr<Projectile>> projectiles;
	bool wasFireHeld = false;

	bool locked = false;
	int mode = CAMERA_FREE;

	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		const LauncherInput inputs = input.captureLauncher();

		if (IsKeyPressed(KEY_UP)) mode = CAMERA_FREE;
		/*else if (IsKeyPressed(KEY_LEFT)) mode = CAMERA_FIRST_PERSON;
		else if (IsKeyPressed(KEY_RIGHT)) mode = CAMERA_ORBITAL;*/

		//if (!(IsMouseButtonDown(MOUSE_BUTTON_RIGHT))) {
			UpdateCamera(camerastar, mode);
		//}

		cams.update(GetFrameTime(), IsMouseButtonDown(MOUSE_BUTTON_RIGHT),
			GetMouseDelta(), GetMouseWheelMove());

		if (inputs.keys[8]) {
			locked = !locked;  
			locked ? EnableCursor(): DisableCursor();
		}
		if (locked) { 
			//camera->target = Vector3{ 0.0f, 0.0f, 0.0f };
			if (!(IsMouseButtonDown(MOUSE_BUTTON_RIGHT))) camerastar->target = Vector3{ -5.0f, 0.0f, 0.0f };
			launcher.aim(inputs, GetFrameTime());
		}
		else { DisableCursor(); }

		const ShotSettings shot = launcher.shotSettings();

		// drawing (maybe put in a different func)
		BeginDrawing();
		ClearBackground(RAYWHITE);
		BeginMode3D(cams.getCamera());
		DrawGrid(20, 1.0f);
		DrawCube({ 0.0f, 0.0f, 0.0f }, 2.0f, 2.0f, 2.0f, RED);

		DrawSphere(shot.origin, shot.projectileKind == ProjectileKind::Heavy ? 0.36f : 0.28f, shot.projectileKind == ProjectileKind::Heavy ? DARKPURPLE : BLUE);
		DrawLine3D(shot.origin, shot.tip, RED);
		DrawSphere(shot.tip, 0.1f, RED);

		EndMode3D();

		DrawText(TextFormat("Azimut    : %.1f deg", launcher.azimuthDeg()), 10, 10, 20, DARKGRAY);
		DrawText(TextFormat("Elevation : %.1f deg", launcher.elevationDeg()), 10, 34, 20, DARKGRAY);
		DrawText(TextFormat("Vitesse   : %.1f m/s", launcher.speed()), 10, 58, 20, DARKGRAY);
		DrawText(TextFormat("Projectile: %s", shot.projectileKind == ProjectileKind::Heavy ? "Heavy" : "Standard"), 10, 82, 20, DARKGRAY);

		if (locked){ DrawText("Shoot Mode", 110, 540, 20, RED); }
		else { DrawText("Spectator Mode", 110, 540, 20, GREEN); }

		EndDrawing();
	}
	// destroy the window and cleanup the OpenGL context
	CloseWindow();
}
