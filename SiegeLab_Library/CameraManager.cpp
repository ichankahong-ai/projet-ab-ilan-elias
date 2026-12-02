#include "CameraManager.h"


CameraManager::CameraManager(Vector3 pos, float radius, float zoom) :controller(pos, radius, zoom)
{
	//camera.position = pos;
	//camera.target = { 0,0,0 };
	//camera.up = { 0, 1, 0 };
	//fovy = 45;
	//camera.projection = CAMERA_PERSPECTIVE;
	////camera.projection = CAMERA_ORTHOGRAPHIC;
	//Xzoom = zoom;
	////camera.fovy = fovy * Xzoom;
}


void CameraManager::update(float dt, bool clic, Vector2 pos, float zooming)
{
	stillclick = clic;

	controller.update(dt, clic, pos, zooming);
}



