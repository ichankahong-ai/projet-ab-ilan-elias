#pragma once

//#include "CameraManager.h"
#include "OrbitCamera.hpp"
#include "raylib.h"

class ICameraController
{
public:
	ICameraController(Vector3 pos, float radius, float zoom);

	void update(float dt, bool clic, Vector2 pos, float zooming);

	Camera3D getCamera() { return orbit.getCamera(); };
	Camera3D* getCamerastar() { return orbit.getCamerastar(); };
private:
	//CameraManager manager;
	OrbitCamera orbit;
	Vector2 oldpos = {0,0};
};

