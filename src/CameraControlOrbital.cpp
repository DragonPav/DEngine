#include "CameraControlOrbital.h"
CameraControlOrbital::CameraControlOrbital(Input* input) : CameraControl(input) {};
void CameraControlOrbital::setup(Camera* came) {
	CameraControl::setup(came);
	if (came == nullptr) return;
	float dx = camera->getCameraPos().getX() - camera->getLookPos().getX();
	float dy = camera->getCameraPos().getY() - camera->getLookPos().getY();
	float dz = camera->getCameraPos().getZ() - camera->getLookPos().getZ();
	radius = sqrt(dx * dx + dy * dy + dz * dz);
	if (radius > 0.0f) {
		pitch = glm::degrees(asin(dy / radius));
		yaw = glm::degrees(atan2(dz, dx));
	} else {
		pitch = 0.0f;
		yaw = 0.0f;
	}
}
void CameraControlOrbital::mousePosCallback(double xpos, double ypos) {
	if (!pressed || camera == nullptr) return;
	#ifdef __ANDROID__
		if (in->getLastPointerId() != pointerId) return;
	#endif
	if (firstPress) {
		lastX = xpos;
		lastY = ypos;
		firstPress = false;
	}

	double xoffset = xpos - lastX;
	#ifdef __ANDROID__
		double yoffset = ypos - lastY;
	#else
		double yoffset = lastY - ypos;
	#endif

	lastX = xpos;
	lastY = ypos;

	xoffset *= sensitivity;
	yoffset *= sensitivity;

	yaw += (float)xoffset;
	pitch += (float)yoffset;

	if (pitch > 89.0f) pitch = 89.0f;
	if (pitch < -89.0f) pitch = -89.0f;

	float yawRad = glm::radians(yaw);
	float pitchRad = glm::radians(pitch);

	Vector3 newPos;
	newPos.setX(camera->getLookPos().getX() + radius * cos(pitchRad) * cos(yawRad));
	newPos.setY(camera->getLookPos().getY() + radius * sin(pitchRad));
	newPos.setZ(camera->getLookPos().getZ() + radius * cos(pitchRad) * sin(yawRad));

	camera->setCameraPos(newPos);
}