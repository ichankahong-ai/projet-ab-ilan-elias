#include "ICameraController.h"
#include <iostream>
#include "raylib.h"
#include "raymath.h"

ICameraController::ICameraController(Vector3 pos, float radius, float zoom): manager(pos, radius, zoom)
{
}

void ICameraController::update(float dt, bool clic, Vector2 pos, float zooming)
{
	if (zooming!=0) {
		//manager.setZoom(manager.getzoom() + zooming);
		std::cout << zooming<<std::endl;
	}

	if (clic){

		//Vector2 difference = oldpos - pos;

		//Vector3 yaw = Vector3RotateByAxisAngle(Vector3(difference.x,0,difference.y), manager.getCamera().up, lookRotation.x);

		//float pitchAngle = -lookRotation.y - lean.y;
		//pitchAngle = Clamp(pitchAngle, -PI / 2 + 0.0001f, PI / 2 - 0.0001f); // Clamp angle so it doesn't go past straight up or straight down
		//Vector3 pitch = Vector3RotateByAxisAngle(yaw, right, pitchAngle);

		//manager.->up = Vector3RotateByAxisAngle(up, pitch, headSin * stepRotation + lean.x);


	}
	oldpos = pos;

	manager.setFovy( manager.getFovy() * manager.getzoom());

	
}
