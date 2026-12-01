#pragma once

#include "Launcher.h"

class InputController
{
public:
    LauncherInput captureLauncher() const;

	const std::vector<int> raylibKeys = {
		KEY_SPACE,          // pitchUp
		KEY_LEFT_CONTROL,   // pitchDown
		KEY_W,              // cameraForward
		KEY_S,              // cameraBackward
		KEY_D,              // yawRight
		KEY_A,              // yawLeft
		KEY_Q,              // cameraLeanLeft
		KEY_E,              // cameraLeanRight
		KEY_ENTER,          // cameraspin
		KEY_K,              // azimuthNegative
		KEY_SEMICOLON,      // azimuthPositive
		KEY_O,              // elevationUp
		KEY_L,              // elevationDown
		KEY_P,              // speedUp
		KEY_I,              // speedDown
		KEY_F,              // shotProj
		KEY_ONE,            // selectStandard
		KEY_TWO             // selectHeavy
	};
};