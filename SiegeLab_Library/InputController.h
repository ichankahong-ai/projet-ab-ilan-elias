#pragma once

#include "Launcher.h"

class InputController
{
public:
    LauncherInput captureLauncher() const;

	const std::vector<int> raylibKeys = {
		KEY_SPACE,KEY_LEFT_CONTROL,         // pitchUp			// pitchDown
		KEY_W,KEY_S,						// cameraForward    // cameraBackward
		KEY_D,KEY_A,						// yawRight         // yawLeft
		KEY_Q,KEY_E,						// cameraLeanLeft   // cameraLeanRight
		KEY_ENTER,							// cameraspin
		KEY_K,KEY_SEMICOLON,				// azimuthNegative  // azimuthPositive
		KEY_O,KEY_L,						// elevationUp      // elevationDown
		KEY_P,KEY_I,						// speedUp          // speedDown
		KEY_F,								// shotProj
		KEY_ONE,KEY_TWO						// selectStandard   // selectHeavy
	};
};