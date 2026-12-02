#pragma once

#include "ICameraController.h"
#include "raylib.h"

class CameraManager
{
public:
	CameraManager(Vector3 pos, float radius, float zoom);

	void update(float dt, bool clic, Vector2 pos, float zooming);

	Camera3D getCamera() { return controller.getCamera(); };
	Camera3D* getCamerastar() { return controller.getCamerastar(); };

	//Camera3D* activecam = controller.getCamerastar();
private:
	ICameraController controller;

	bool stillclick = false;

//public:
//	CameraManager(Vector3 pos, float radius, float zoom);
//
//	Camera3D getCamera() { return camera; };
//	Camera3D* getCamerastar() { return &camera; };
//	float getzoom() { return Xzoom; }
//	void setZoom(float zoom) { Xzoom = zoom; }
//	float getFovy() { return fovy; }
//	void setFovy(float newy) { camera.fovy = newy; };
//private:
//	Camera3D camera{};
//	float Xzoom;
//	float fovy;


};

