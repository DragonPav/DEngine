#pragma once
#include "CameraControl.h"
/** @class CameraControlOrbital
 * @brief Used for control orbital camera
*/
class CameraControlOrbital : public CameraControl {
private:
	float radius = 0.0f;
protected:
	void mousePosCallback(double xpos, double ypos) override;
public:
	CameraControlOrbital(Input* input);
	void setup(Camera* came) override;
};