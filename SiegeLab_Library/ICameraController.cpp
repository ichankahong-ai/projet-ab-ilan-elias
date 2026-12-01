#include "ICameraController.h"
#include <iostream>
#include "raylib.h"
#include "raymath.h"

ICameraController::ICameraController(Vector3 pos, float radius, float zoom): orbit(pos, radius, zoom)
{
}

void ICameraController::update(float dt, bool clic, Vector2 pos, float zooming)
{
	if (zooming!=0) {
		//manager.setZoom(manager.getzoom() + zooming);
		std::cout << zooming<<std::endl;
	}

	if (clic){

		//const Vector3 up = { 0.0f, 1.0f, 0.0f };
		//const Vector3 targetOffset = { 0.0f, 0.0f, -1.0f };

		//Vector2 difference = oldpos - pos;

		////std::cout << difference.x << std::endl;
		////std::cout << difference.y << std::endl;

		//Vector3 yaw = Vector3RotateByAxisAngle(orbit.getCamera().position, up, difference.x);

		//std::cout << yaw.x << std::endl;
		//std::cout << yaw.y << std::endl;
		//std::cout << yaw.z << std::endl;

		////// Clamp view up
		////float maxAngleUp = Vector3Angle(up, yaw);
		////maxAngleUp -= 0.001f; // Avoid numerical errors
		////if (-(difference.y) > maxAngleUp) { difference.y = -maxAngleUp; }

		////// Clamp view down
		////float maxAngleDown = Vector3Angle(Vector3Negate(up), yaw);
		////maxAngleDown *= -1.0f; // Downwards angle is negative
		////maxAngleDown += 0.001f; // Avoid numerical errors
		////if (-(difference.y) < maxAngleDown) { difference.y = -maxAngleDown; }

		//// Up and down
		//Vector3 right = Vector3Normalize(Vector3CrossProduct(yaw, up));

		//float pitchAngle = -difference.y;
		//pitchAngle = Clamp(pitchAngle, -PI / 2 + 0.0001f, PI / 2 - 0.0001f); // Clamp angle so it doesn't go past straight up or straight down
		//Vector3 pitch = Vector3RotateByAxisAngle(yaw, right, pitchAngle);


		////std::cout << pitch.x << std::endl;
		////std::cout << pitch.y << std::endl;
		////std::cout << pitch.z << std::endl;


		////manager.getCamerastar() -> up = Vector3RotateByAxisAngle(manager.getCamera().up, pitch, difference.x*0.01);
		//orbit.getCamerastar()->target = Vector3Add(orbit.getCamerastar()->target, pitch*0.01);

	}
	oldpos = pos;

	orbit.setFovy(orbit.getFovy() * orbit.getzoom());

	
}
