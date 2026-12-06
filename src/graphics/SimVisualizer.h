#pragma once

#include <GL/glew.h>
#include <GL/glut.h>
#include <glm/glm.hpp>

#include "Camera.h"

/**
* @namespace SimVisualizer
* @brief A namespace for the simulation's core graphics rendering loop and its initialization.
*/
namespace SimVisualizer
{
    /**
    * Initializes freeglut and ImGUI with all necessary parameters.
    */
    void init(int argc, char** argv);

    /**
    * The glut timer function for the SimVisualizer. Updates the display.
    */
    void timer(int value);

    /**
    * The reshape function for the SimVisualizer. Handles proper window-reshape modifications
    * and calls ImGui_ImplGLUT_ReshapeFunc because it overrides ImGui_ImplGLUT_InstallFuncs.
    */
    void reshape(int width, int height);

    /** 
    * Handles the GLUT window close event. Calls Console::freeTerminal().
    * On linux, if the application exits without freeTerminal(), the terminal 
    * will still be captured by readline after exiting.
    */
    void onWindowClose();

    /**
    * The main render method of the SimVisualizer. Other render calls branch from here.
    * Assumes that 'init' has already been called.
    */
    void render();

    /**
    * Updates the camera's position and matrices based on the current user inputs.
    */
    void updateCamera();

    /**
    * If the camera is in orbit navigation mode, this function either
    * - resets the orbit target to the origin if no wasp is selected
    * - or sets it to the current position of the selected wasp (once, does not follow it)
    */
    void centerCamera();

    /**
    * Jumps the camera close to and turns it to look at the given position.
    */
    void jumpToAndLookAt(const glm::vec3& position);

    const Camera& getCamera();
};
