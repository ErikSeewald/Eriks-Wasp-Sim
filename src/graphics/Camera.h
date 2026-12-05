#pragma once

#include <glm/glm.hpp>

/**
* @struct Camera
* @brief A struct holding position, direction, pitch, and yaw of the glut camera.
*/
struct Camera 
{
	glm::vec3 position;
	glm::vec3 direction;

	glm::mat4 projection;
	glm::mat4 view;

	float pitchRad = -0.53f;
	float yawRad = -2.35f;

	// Only for orbit mode
	glm::vec3 orbitTarget = glm::vec3(0.0);
	float orbitDistance = 30.0f;
};

/**
* @namespace CameraSettings
* @brief Namespace for important settings related to the camera used for rendering the simulation.
*/
namespace CameraSettings
{
	static const float NEAR_CLIP = 0.1f;
	static const float FAR_CLIP = 1000.0f;
	static const float FOV_DEGREES = 60.0f;
	static const float FOV_RADIANS = glm::radians(FOV_DEGREES);
	static const glm::vec3 UP_VECTOR(0.0f, 1.0f, 0.0f);
    static const glm::vec3 ZERO_VECTOR(0.0f, 0.0f, 0.0f);
	
	/**
    * @enum NavigationMode
    * @brief An enum of different possible naviagtion modes for the camera.
    */
    enum class NavigationMode
    {
		WALK, // Movement via WASD and arrow keys
		ORBIT // Movement and rotation around a target via mouse
	};
}