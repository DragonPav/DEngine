#pragma once
#include "CameraControl.h"
/** @class CameraControlFirst
 * @brief Used for control first view camera
*/
class CameraControlFirst : public CameraControl {
public:
	CameraControlFirst(Input* input);
	void setup(Camera* came) override;
protected:
	void mousePosCallback(double xpos, double ypos) override;
};