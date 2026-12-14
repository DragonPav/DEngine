#pragma once
#include "Object3D.h"
class ObjectInstance : public Object3D {
private:
	GLuint instanceVBO = 0;
	std::vector<glm::mat4> instances;
	size_t maxCapacity = 0;
	bool isDirty = false;
	GLint useInstancingLocation = -1;
	GLint shadowUseInstancingLocation = -1;
public:
	using Object3D::Object3D;
	~ObjectInstance() override;
	void initFrom(std::unique_ptr<Object3D> source, size_t maxInstances, bool isDynamic = true);
	void setupInstanced(size_t maxInstances, bool isDynamic = true);
	size_t addInstance(const glm::mat4& transform);
	void updateInstance(size_t index, const glm::mat4& transform);
	void clearInstances();
	size_t getInstanceCount();
	void render(Program* currentProgram, bool isShadowPass);
	void dispose();
};