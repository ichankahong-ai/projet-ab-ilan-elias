#include "InputController.h"

#include "raylib.h"
//#include <vector>




LauncherInput InputController::captureLauncher() const
{
    LauncherInput in;

    in.keys[8] = true;
    in.keys[15] = true;
    in.keys[16] = true;
    in.keys[17] = true;

    for (int i = 0; i < 18; ++i){
        if (in.keys[i]) { in.keys[i] = IsKeyPressed(raylibKeys[i]); }
        else { in.keys[i] = IsKeyDown(raylibKeys[i]); }
    }
        

    // 0         in.pitchUp = IsKeyDown(KEY_SPACE);
    // 1         in.pitchDown = IsKeyDown(KEY_LEFT_CONTROL);
    // 2         in.cameraForward = IsKeyDown(KEY_W);
    // 3         in.cameraBackward = IsKeyDown(KEY_S);
    // 4         in.yawRight = IsKeyDown(KEY_D);
    // 5         in.yawLeft = IsKeyDown(KEY_A);
    // 6         in.cameraLeanLeft = IsKeyDown(KEY_Q);
    // 7         in.cameraLeanRight = IsKeyDown(KEY_E);

    // 8         in.cameraspin = IsKeyPressed(KEY_ENTER);

    // 9         in.azimuthNegative = IsKeyDown(KEY_K);
    // 10        in.azimuthPositive = IsKeyDown(KEY_SEMICOLON);
    // 11        in.elevationUp = IsKeyDown(KEY_O);
    // 12        in.elevationDown = IsKeyDown(KEY_L);
    // 13        in.speedUp = IsKeyDown(KEY_P);
    // 14        in.speedDown = IsKeyDown(KEY_I);
    // 15        in.shotProj= IsKeyPressed(KEY_F);

    // 16        in.selectStandard = IsKeyPressed(KEY_ONE);
    // 17        in.selectHeavy = IsKeyPressed(KEY_TWO);

    return in;
}