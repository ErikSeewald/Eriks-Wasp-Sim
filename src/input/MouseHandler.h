#pragma once

#include "Camera.h"

/**
* @namespace MouseHandler
* @brief A namespace for all methods to handle mouse input from the user.
*/
namespace MouseHandler
{
    void mouseClick(int button, int state, int x, int y);

    void mouseMotion(int x, int y);

    void mouseWheel(int wheel, int direction, int x, int y);

    void updateOrbitCamera(Camera* camera);
}