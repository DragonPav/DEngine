#include "CameraControlFirst.h"
CameraControlFirst::CameraControlFirst(Input* input) : CameraControl(input) {};
void CameraControlFirst::setup(Camera* came) {
	CameraControl::setup(came);
	if (camera == nullptr) return;

	float dx = camera->getLookPos().getX() - camera->getCameraPos().getX();
	float dy = camera->getLookPos().getY() - camera->getCameraPos().getY();
	float dz = camera->getLookPos().getZ() - camera->getCameraPos().getZ();

	float length = sqrt(dx * dx + dy * dy + dz * dz);
	if (length > 0.0f) {
		pitch = glm::degrees(asin(dy / length));
		yaw = glm::degrees(atan2(dz, dx));
	} else {
		pitch = 0.0f;
		yaw = -90.0f;
	}
}
void CameraControlFirst::mousePosCallback(double xpos, double ypos) {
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
	double yoffset = lastY - ypos;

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

	Vector3 front;
	front.setX(cos(pitchRad) * cos(yawRad));
	front.setY(sin(pitchRad));
	front.setZ(cos(pitchRad) * sin(yawRad));

	Vector3 newLookPos;
	newLookPos.setX(camera->getCameraPos().getX() + front.getX());
	newLookPos.setY(camera->getCameraPos().getY() + front.getY());
	newLookPos.setZ(camera->getCameraPos().getZ() + front.getZ());

	camera->lookAt(newLookPos);
}