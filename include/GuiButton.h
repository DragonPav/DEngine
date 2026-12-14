#pragma once
#include "GuiElement.h"
#include "GuiText.h"
/** @class GuiButton
 * @brief `GuiElement` which can be interacted with user
 */
class GuiButton : public GuiElement {
private:
	std::function<void()> onClickCallback = nullptr;
	std::function<bool(int, int)> onMouseCallback = nullptr;
	bool isHovered = false;
	bool isPressed = false;
public:
	Texture* texture = nullptr;
	GuiButton(Vector2 pos, Vector2 sz, Camera* guiCam, Texture* tex, std::function<void()> callback);
	/** @brief Check if mouse hover button, then `isHovered` will be set to `true`, `false` otherwise */
	bool checkMousePosition(double mouseX, double mouseY);
	/** @brief `Input` mouse callback handler */
	bool handleMouseClick(int button, int action);
	/** @brief Set mouse button event callback */
	void setMouseCallback(std::function<bool(int, int)> callback);
	/** @brief Draw element */
	virtual void draw(Program* guiProgram) override;
};