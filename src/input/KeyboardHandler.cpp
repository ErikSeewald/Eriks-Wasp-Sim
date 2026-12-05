#include "KeyboardHandler.h"
#include "SimVisualizer.h"
#include "UI.h"

   #include <iostream>

namespace KeyboardHandler
{
    bool keyStates[256];
    bool specialKeyStates[256];

    /**
    * Updates the given Camera position and tilt based on the registered user inputs.
    *
    * @param camera - the Camera to update
    */
    void updateCamera(Camera* camera)
    {
        float deltaTime = ImGui::GetIO().DeltaTime;
        float cameraSpeed = 30.0f * deltaTime;
        float radAngleSpeed = 2.0f * deltaTime;

        if (keyStates[' ']) { cameraSpeed *= 0.1f; }

        if (keyStates['w'])
        {
            camera->position.x += camera->direction.x * cameraSpeed;
            camera->position.y += camera->direction.y * cameraSpeed;
            camera->position.z += camera->direction.z * cameraSpeed;
        }
        if (keyStates['s'])
        {
            camera->position.x -= camera->direction.x * cameraSpeed;
            camera->position.y -= camera->direction.y * cameraSpeed;
            camera->position.z -= camera->direction.z * cameraSpeed;
        }
        if (keyStates['a'])
        {
            camera->position.x += camera->direction.z * cameraSpeed;
            camera->position.z -= camera->direction.x * cameraSpeed;
        }

        if (keyStates['d'])
        {
            camera->position.x -= camera->direction.z * cameraSpeed;
            camera->position.z += camera->direction.x * cameraSpeed;
        }

        if (specialKeyStates[GLUT_KEY_UP])
        {
            camera->pitchRad += radAngleSpeed;
            if (camera->pitchRad > 1.55f) camera->pitchRad = 1.55f;
        }

        if (specialKeyStates[GLUT_KEY_DOWN])
        {
            camera->pitchRad -= radAngleSpeed;
            if (camera->pitchRad < -1.55f) camera->pitchRad = -1.55f;
        }

        if (specialKeyStates[GLUT_KEY_LEFT])
        {
            camera->yawRad -= radAngleSpeed;
        }

        if (specialKeyStates[GLUT_KEY_RIGHT])
        {
            camera->yawRad += radAngleSpeed;
        }

        camera->direction = glm::vec3(
            cos(camera->yawRad) * cos(camera->pitchRad),
            sin(camera->pitchRad),
            sin(camera->yawRad) * cos(camera->pitchRad)
        );
    }


    /**
    * Handles all GLUT keyboard down events.
    */
    void keyboardDown(unsigned char key, int x, int y)
    {
        key = std::tolower(key);

        UI::UI_STATE* uiState = UI::getUIState();

        if (key == 'p')
        {
            uiState->isPaused = !uiState->isPaused;
        }

        if (key == 'n')
        {
            if (uiState->cameraNavigation == CameraSettings::NavigationMode::WALK)
            { uiState->cameraNavigation = CameraSettings::NavigationMode::ORBIT; }

            else if (uiState->cameraNavigation == CameraSettings::NavigationMode::ORBIT)
            { uiState->cameraNavigation = CameraSettings::NavigationMode::WALK; }
        }

        if (key == 'c')
        {
            SimVisualizer::centerCamera();
        }

        keyStates[key] = true;

    }

    /**
    * Handles all GLUT keyboard up events.
    */
    void keyboardUp(unsigned char key, int x, int y)
    {
        key = std::tolower(key);
        keyStates[key] = false;
    }

    /**
    * Handles all special key (i.e. arrow keys) GLUT keyboard down events.
    */
    void specialKeyDown(int key, int x, int y)
    {
        specialKeyStates[key] = true;
    }

    /**
    * Handles all special key (i.e. arrow keys) GLUT keyboard up events.
    */
    void specialKeyUp(int key, int x, int y)
    {
        specialKeyStates[key] = false;
    }
}