#include "pch.h"
#include "Game.h"
#include "raylib.h"
#include "raymath.h"

#include "InputController.h"
//#include "Launcher.h"
#include "OrbitCamera.hpp" // To implement
#include "ProjectileType.h"
#include "Projectile.h"
#include "RaylibConvert.h"

#define MAX_BULLETS 20

void Game::Run()
{
	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(800, 600, "Hello Raylib");

	OrbitCamera orbit({ 2.0f, 1.5f, 0.0f }, 12.0f, 90.0f);
	Camera3D* camera = orbit.getCamerastar();

	Launcher launcher;
	InputController input;

	//std::vector<std::unique_ptr<Projectile>> projectiles[MAX_BULLETS];
	std::vector<Projectile> projectiles;
	//projectiles.reserve(MAX_BULLETS);
	//projectiles.resize(MAX_BULLETS);
	for (int i = 0; i < MAX_BULLETS; ++i)
	{
		projectiles.push_back(StandardProjectile());
	}
	

	int bulletCount = 0;

	bool locked = false;
	int mode = CAMERA_FREE;

	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		const LauncherInput inputs = input.captureLauncher();

		//if (IsKeyPressed(KEY_UP)) mode = CAMERA_FREE;
		//else if (IsKeyPressed(KEY_LEFT)) mode = CAMERA_FIRST_PERSON;
		//else if (IsKeyPressed(KEY_RIGHT)) mode = CAMERA_ORBITAL;
		UpdateCamera(camera, mode);

		orbit.update(GetFrameTime(), IsMouseButtonDown(MOUSE_BUTTON_RIGHT),
			GetMouseDelta(), GetMouseWheelMove());

		if (inputs.cameraspin) {
			locked = !locked;  
			locked ? EnableCursor(): DisableCursor();
		}
		if (locked) { 
			camera->target = Vector3{ 0.0f, 0.0f, 0.0f };
			launcher.aim(inputs, GetFrameTime());
		}
		else { DisableCursor(); }

		const ShotSettings shot = launcher.shotSettings();

		//for (auto& p : *(projectiles)) p->body().integrate(GetFrameTime());
		//for (auto& p : projectiles) p.body().integrate(GetFrameTime());

		const bool fireHeld = locked && inputs.shotProj;
		if (fireHeld)
		{
			if (bulletCount < MAX_BULLETS)
			{
				//std::unique_ptr<Projectile> ball = std::make_unique<StandardProjectile>(shot);

				//(projectiles[bulletCount]).fire(shot) ;

				bulletCount++;
			}
			//if (shot.projectileKind == ProjectileKind::Heavy)
			//	projectiles.push_back(std::make_unique<HeavyProjectile>(shot));
			//else
			//	projectiles.push_back(std::make_unique<StandardProjectile>(shot));
		}

		//if (IsKeyPressed(KEY_R)) projectiles.clear();

		// drawing
		BeginDrawing();
		ClearBackground(RAYWHITE);
		BeginMode3D(orbit.getCamera());
		DrawGrid(20, 1.0f);
		DrawCube({ 0.0f, 0.0f, 0.0f }, 2.0f, 2.0f, 2.0f, RED);

		const ::Vector3 launcherPos = toRaylib(shot.origin);
		DrawSphere(launcherPos, shot.projectileKind == ProjectileKind::Heavy ? 0.36f : 0.28f, shot.projectileKind == ProjectileKind::Heavy ? DARKPURPLE : BLUE);
		DrawLine3D(launcherPos, toRaylib(shot.tip), RED);
		DrawSphere(toRaylib(shot.tip), 0.1f, RED);

		//for (const auto& p : *(projectiles)) p->draw();
		//for (const auto& p : projectiles) p.draw();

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
