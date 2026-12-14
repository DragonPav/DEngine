#include "CameraControl.h"
CameraControl::CameraControl(Input* input) {
	in = input;
	buttonCbId = input->addMouseButtonCallback([this](int button, int action) -> bool {this->mouseButtonCallback(button, action); return false;});
	moveCbId = input->addMousePosCallback([this](double xpos, double ypos) -> bool { this->mousePosCallback(xpos, ypos); return false;});
}
CameraControl::~CameraControl() {
	in->removeMouseButtonCallback(buttonCbId);
	in->removeMousePosCallback(moveCbId);
}
void CameraControl::mouseButtonCallback(int button, int action) {
	if (button == 0) {
		if (action == Input::KEY_PRESSED) {
			#ifdef __ANDROID__
				if (pressed) return;
				pointerId = in->getLastPointerId();
			#endif
			pressed = true;
			firstPress = true;
		} else if (action == Input::KEY_RELEASED) {
			#ifdef __ANDROID__
				if (in->getLastPointerId() != pointerId) return;
				pointerId = -1;
			#endif
			pressed = false;
		}
	}
}
void CameraControl::setup(Camera* came) {
	camera = came;
    pressed = false;
    firstPress = true;
}
void CameraControl::setSensitivity(float sense) {
	sensitivity = sense;
}