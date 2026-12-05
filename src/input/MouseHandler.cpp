#include "MouseHandler.h"

#include <GL/glut.h>
#include "UI.h"
#include "MouseRayCast.h"
#include "KeyboardHandler.h"
#include "imgui.h"

namespace MouseHandler
{
    int lastMouseX = 0;
    int lastMouseY = 0;

    // CAMERA ORBIT NAVIGATION
    bool shiftDown = false;
    bool orbitDragging = false;
    float orbitZoomDelta = 0.0f;

    float orbitMouseDeltaX = 0.0f;
    float orbitMouseDeltaY = 0.0f;

    float orbitPanDeltaX = 0.0f;
    float orbitPanDeltaY = 0.0f;


    void mouseClick(int button, int state, int x, int y)
    {
        // Shift needs to be set here because only the click callback has access to the glut modifiers.
        int modifiers = glutGetModifiers();
        shiftDown = (modifiers & GLUT_ACTIVE_SHIFT) != 0;

        // Call the imgui MouseFunc. If the mouse event occurred inside the gui, return afterwards.
        // If not, then move on to the custom mouse handling functions.
        ImGui_ImplGLUT_MouseFunc(button, state, x, y);
        if (ImGui::GetIO().WantCaptureMouse)
        {
            return;
        }

        UI::UI_STATE* uiState = UI::getUIState();

        // MIDDLE CLICK
        if (button == GLUT_MIDDLE_BUTTON && uiState->cameraNavigation == CameraSettings::NavigationMode::ORBIT)
        {
            if (state == GLUT_DOWN)
            {
                orbitDragging = true;

                lastMouseX = x;
                lastMouseY = y;
            }
            else if (state == GLUT_UP)
            {
                orbitDragging = false;
            }
        }

        //LEFT CLICK
        else if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
        {
            uiState->selectedWasp = MouseRayCast::selectWasp(x, y);
            
            // Clear the selected contract if the newly selected wasp is not a partner in it.
            // (Too much risk for confusion otherwise)
            if (uiState->selectedContract != nullptr) 
            {
                bool isPartner = false;
                for (const Wasp* partner : uiState->selectedContract->getPartners())
                {
                    if (partner == uiState->selectedWasp) 
                    { 
                        isPartner = true;
                        break;
                    }
                }
                if (!isPartner) { uiState->selectedContract = nullptr; }
            }
        } 
    }

    void mouseMotion(int x, int y)
    {
        ImGui_ImplGLUT_MotionFunc(x, y);
        if (!orbitDragging || ImGui::GetIO().WantCaptureMouse)
        {
            return;
        }

        float dx = (float) (x - lastMouseX);
        float dy = (float) (y - lastMouseY);

        lastMouseX = x;
        lastMouseY = y;

        // PAN 
        if (shiftDown)
        {
            // Only try panning if no wasp is selected. 
            // Otherwise panning messes with the camera trying to follow the wasp.
            if (UI::getUIState()->selectedWasp == nullptr)
            {
                orbitPanDeltaX += dx;
                orbitPanDeltaY += dy;
            }
        }

        // ROTATE
        else
        {
            orbitMouseDeltaX += dx;
            orbitMouseDeltaY += dy;
        }
    }

    void mouseWheel(int wheel, int direction, int x, int y)
    {
        ImGui_ImplGLUT_MouseWheelFunc(wheel, direction, x, y);
        if (ImGui::GetIO().WantCaptureMouse) { return; }

        if (UI::getUIState()->cameraNavigation == CameraSettings::NavigationMode::ORBIT)
        {
            orbitZoomDelta += (float) direction;
        }
    }

    void updateOrbitCamera(Camera* camera)
    {
        // Add accumulated deltas
        const float mouseSensitivity = 0.005f;
        camera->yawRad += orbitMouseDeltaX * mouseSensitivity;
        camera->pitchRad -= orbitMouseDeltaY * mouseSensitivity;

        const float zoomFactor = 0.9f;
        if (orbitZoomDelta != 0.0f)
        {
            camera->orbitDistance *= glm::pow(zoomFactor, orbitZoomDelta);
        }

        // Prevent zooming too close or too far
        camera->orbitDistance = glm::clamp(camera->orbitDistance, 0.1f, 800.0f);

        // Clamp pitch to prevent flipping
        camera->pitchRad = glm::clamp(camera->pitchRad, -1.55f, 1.55f);

        // Direction from camera toward the target
        camera->direction = glm::vec3(
            cos(camera->yawRad) * cos(camera->pitchRad),
            sin(camera->pitchRad),
            sin(camera->yawRad) * cos(camera->pitchRad)
        );

        // Override target with selected wasp position if available
        Wasp* selectedWasp = UI::getUIState()->selectedWasp;
        camera->orbitTarget = selectedWasp == nullptr ? camera->orbitTarget : selectedWasp->position;

        // Pan target in camera space using camera-local right and up vectors
        glm::vec3 cameraRight = glm::normalize(glm::cross(camera->direction, CameraSettings::UP_VECTOR));
        glm::vec3 cameraUp = glm::normalize(glm::cross(cameraRight, camera->direction));

        const float panSensitivity = 0.0005f;
        float panScale = camera->orbitDistance * panSensitivity;
        camera->orbitTarget += cameraRight * (-orbitPanDeltaX * panScale);
        camera->orbitTarget += cameraUp * (orbitPanDeltaY * panScale);

        // Keep the camera at a fixed distance from the target.
        camera->position = camera->orbitTarget - camera->direction * camera->orbitDistance;
        
        // Reset accumulated deltas
        orbitMouseDeltaX = 0.0f;
        orbitMouseDeltaY = 0.0f;
        orbitPanDeltaX = 0.0f;
        orbitPanDeltaY = 0.0f;
        orbitZoomDelta = 0.0f;
    }
}