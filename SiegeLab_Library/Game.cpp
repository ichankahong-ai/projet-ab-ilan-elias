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
#include "BlockType.h"
#include "PhysicsWorld.h"
#include "LevelBuilder.h"
#include "DamageSystem.h"
#include "RaylibConvert.h"
#include <iostream>

#define MAX_BULLETS 30

template <int kCapacity>
void BuildLevel(PhysicsWorld& world, SceneObjects<kCapacity>& scene,
	LevelBuilder& builder, DamageSystem<kCapacity>& damage)
{
	world.unsubscribe(damage);
	scene.Clear();                     
	world.clearPairHistory();
	builder.buildPillarCube(scene, world);
	damage.setTarget(builder.buildCage(scene, world));  
	world.subscribe(damage);      
}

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

	PhysicsWorld world;

	cyclone::CollisionPlane ground;
	ground.direction = cyclone::Vector3(0, 1, 0);
	ground.offset = 0;
	world.registerPlane(ground);

	SceneObjects<MAX_BULLETS> scene;
	scene.SetBeforeDestroy([&world](EntityId id, GameEntity&) { world.unregisterObject(id); });

	LevelBuilder levelBuilder;
	levelBuilder.buildPillarCube(scene, world);
	levelBuilder.buildCage(scene, world);

	DamageSystem<MAX_BULLETS> damage(scene, CageBlock::kBreakSpeed);
	BuildLevel(world, scene, levelBuilder, damage);

	constexpr float kFixedDt = 1.0f / 60.0f;
	float accumulator = 0.0f;

	bool locked = false;
	int mode = CAMERA_FREE;

	// game loop
	while (!WindowShouldClose())
	{
		const Input inputs = input.captureLauncher();

		UpdateCamera(camerastar, mode);

		cams.update(GetFrameTime(), IsMouseButtonDown(MOUSE_BUTTON_RIGHT),
			GetMouseDelta(), GetMouseWheelMove());

		if (inputs.keys[8]) {
			locked = !locked;
			locked ? EnableCursor() : DisableCursor();
		}
		if (locked) {
			if (!(IsMouseButtonDown(MOUSE_BUTTON_RIGHT))) camerastar->target = Vector3{ -5.0f, 0.0f, 0.0f };
			launcher.aim(inputs, GetFrameTime());
		}
		else { DisableCursor(); }

		const ShotSettings shot = launcher.shotSettings();

		const bool fireHeld = locked && inputs.keys[15];
		if (fireHeld && shot.projectileKind != ProjectileKind::None)
		{
			const EntityId id = (shot.projectileKind == ProjectileKind::Heavy)
				? scene.CreateEntity<HeavyProjectile>(shot)
				: scene.CreateEntity<StandardProjectile>(shot);

			if (GameEntity* entity = scene.Get(id)) entity->registerPhysics(world, id);
		}

		if (IsKeyPressed(KEY_R))
		{
			BuildLevel(world, scene, levelBuilder, damage);
		}

		accumulator += std::min(GetFrameTime(), 0.25f);
		while (accumulator >= kFixedDt)
		{
			world.step(kFixedDt);

			scene.ForEach([&](EntityId id, GameEntity& e) {
				e.age(kFixedDt);
				if (e.expired())
					scene.RequestRemove(id);
				});
			scene.FlushRemovals();

			accumulator -= kFixedDt;
		}

		// drawing
		BeginDrawing();
		ClearBackground(RAYWHITE);
		BeginMode3D(cams.getCamera());
		DrawGrid(20, 1.0f);

		const ::Vector3 launcherPos = toRaylib(shot.origin);
		DrawSphere(launcherPos, shot.projectileKind == ProjectileKind::Heavy ? 0.36f : 0.28f, shot.projectileKind == ProjectileKind::Heavy ? DARKPURPLE : BLUE);
		DrawLine3D(launcherPos, toRaylib(shot.tip), RED);
		DrawSphere(toRaylib(shot.tip), 0.1f, RED);

		scene.ForEach([](EntityId, GameEntity& e) { e.draw(); });

		EndMode3D();

		DrawText(TextFormat("Azimut    : %.1f deg", launcher.azimuthDeg()), 10, 10, 20, DARKGRAY);
		DrawText(TextFormat("Elevation : %.1f deg", launcher.elevationDeg()), 10, 34, 20, DARKGRAY);
		DrawText(TextFormat("Vitesse   : %.1f m/s", launcher.speed()), 10, 58, 20, DARKGRAY);
		DrawText(TextFormat("Projectile: %s", shot.projectileKind == ProjectileKind::Heavy ? "Heavy" : "Standard"), 10, 82, 20, DARKGRAY);

		if (locked) { DrawText("Shoot Mode", 110, 540, 20, RED); }
		else { DrawText("Spectator Mode", 110, 540, 20, GREEN); }

		EndDrawing();
	}
	CloseWindow();
}