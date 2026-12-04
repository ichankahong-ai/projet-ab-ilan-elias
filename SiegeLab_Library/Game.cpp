#include "pch.h"
#include "Game.h"
#include "raylib.h"
#include "raymath.h"

#include "InputController.h"
#include "CameraManager.h"
//#include "Launcher.h"
#include "SceneObjects.h"
#include "OrbitCamera.hpp" // To implement
#include "ProjectileType.h"
#include "Projectile.h"
#include "RaylibConvert.h"
#include <iostream>

#define MAX_BULLETS 300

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

	BasicSceneObjects<MAX_BULLETS> scene;

	/*std::vector<std::unique_ptr<Projectile>> projectiles;

	for (int i = 0; i < MAX_BULLETS; ++i)
	{
		projectiles.push_back(std::make_unique<StandardProjectile>());
	}*/
	

	int bulletCount = 0;
	int bulletDisabledCount = 0;

	float age = 0.0f;
	float lifeTime = 10.0f;

	bool locked = false;
	int mode = CAMERA_FREE;

	// game loop
	while (!WindowShouldClose())		
	{
		if (bulletCount >= MAX_BULLETS)
		{
			bulletCount = 0;
			bulletDisabledCount = 0;
		}

		const LauncherInput inputs = input.captureLauncher();

		UpdateCamera(camerastar, mode);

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

		scene.forEach([&](EntityId id, GameEntity& e) {
			e.body().integrate(GetFrameTime());
			if (e.body().getPosition().y < 0.0f) {
				cyclone::Vector3 velocity = e.body().getVelocity();
				e.body().setVelocity({ velocity.x, velocity.y * -1.f, velocity.z });
			}

			e.age(GetFrameTime());
			if (e.expired())
				scene.requestRemove(id);

		});

		scene.flushRemovals();
		/*for (auto& p : (projectiles)) {
			if (p->kind() != ProjectileKind::None) p->body().integrate(GetFrameTime());
			if (p->body().getPosition().y  < 0.0f) {
				cyclone::Vector3 velocity = p->body().getVelocity();
				p->body().setVelocity({ velocity.x, velocity.y * -1.f, velocity.z });
			}
		}*/


		const bool fireHeld = locked && inputs.keys[15];
		if (fireHeld)
		{
			/*if (bulletCount < MAX_BULLETS)
			{

				projectiles[bulletCount]->fire(shot) ;

				bulletCount++;
			}*/

			if (shot.projectileKind == ProjectileKind::None)
				return;

			const EntityId id = (shot.projectileKind == ProjectileKind::Heavy)
				? scene.createEntity<HeavyProjectile>(shot)
				: scene.createEntity<StandardProjectile>(shot);

		}

		if (IsKeyPressed(KEY_R)) scene.clear();

		
		
		/*for (int i = 0; i < bulletCount; i++)
		{
			if (projectiles[i]->kind() != ProjectileKind::None)
			{
				projectiles[i]->timer += GetFrameTime();

				if (projectiles[i]->timer > 2.0f)
				{
					projectiles[i]->setKind(ProjectileKind::None);
					projectiles[i]->timer = 0.0f;
				}
			}
		}*/
		
		/*if (IsKeyPressed(KEY_R)) projectiles.clear();*/

		// drawing
		BeginDrawing();
		ClearBackground(RAYWHITE);
		BeginMode3D(cams.getCamera());
		DrawGrid(20, 1.0f);
		DrawCube({ 0.0f, 0.0f, 0.0f }, 2.0f, 2.0f, 2.0f, RED);

		const ::Vector3 launcherPos = toRaylib(shot.origin);
		DrawSphere(launcherPos, shot.projectileKind == ProjectileKind::Heavy ? 0.36f : 0.28f, shot.projectileKind == ProjectileKind::Heavy ? DARKPURPLE : BLUE);
		DrawLine3D(launcherPos, toRaylib(shot.tip), RED);
		DrawSphere(toRaylib(shot.tip), 0.1f, RED);

		//for (const auto& p : (projectiles))if (p->kind() != ProjectileKind::None) p->draw();
		scene.forEach([](EntityId, GameEntity& e) { e.draw(); });

		EndMode3D();

		DrawText(TextFormat("Azimut    : %.1f deg", launcher.azimuthDeg()), 10, 10, 20, DARKGRAY);
		DrawText(TextFormat("Elevation : %.1f deg", launcher.elevationDeg()), 10, 34, 20, DARKGRAY);
		DrawText(TextFormat("Vitesse   : %.1f m/s", launcher.speed()), 10, 58, 20, DARKGRAY);
		DrawText(TextFormat("Projectile: %s", shot.projectileKind == ProjectileKind::Heavy ? "Heavy" : "Standard"), 10, 82, 20, DARKGRAY);

		if (locked){ DrawText("Shoot Mode", 110, 540, 20, RED); }
		else { DrawText("Spectator Mode", 110, 540, 20, GREEN); }

		EndDrawing();
	}
	CloseWindow();
}
