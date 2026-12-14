#include "ObjectInstance.h"
#include "Logger.h"
ObjectInstance::~ObjectInstance() {
	dispose();
}
void ObjectInstance::initFrom(std::unique_ptr<Object3D> source, size_t maxInstances, bool isDynamic) {
	if (source == nullptr) return;
	if (source->getTexture() != nullptr) this->setTexture(source->getTexture());
	if (source->normalMap != nullptr) this->setNormalMap(source->normalMap);
	this->setPolygonMode(source->getPolygonMode());
	this->vertexBuffer = std::move(source->vertexBuffer);
	this->indexBuffer = std::move(source->indexBuffer);
	this->texBuffer = std::move(source->texBuffer);
	this->normalBuffer = std::move(source->normalBuffer);
	if (source->b.VAO != 0) {
		this->b = source->b;
		source->b = ObjectBuffer();
		maxCapacity = maxInstances;
		instances.reserve(maxInstances);
		glBindVertexArray(b.VAO);
		glGenBuffers(1, &instanceVBO);
		glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
		glBufferData(GL_ARRAY_BUFFER, maxInstances * sizeof(glm::mat4), nullptr, isDynamic ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW);
		size_t vec4Size = sizeof(glm::vec4);
		for (int i = 0; i < 4; i++) {
			GLuint loc = 4 + i;
			glEnableVertexAttribArray(loc);
			glVertexAttribPointer(loc, 4, GL_FLOAT, GL_FALSE, 4 * vec4Size, (void*)(i * vec4Size));
			glVertexAttribDivisor(loc, 1);
		}
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);
	} else {
		setupInstanced(maxInstances, isDynamic);
	}
}
void ObjectInstance::setupInstanced(size_t maxInstances, bool isDynamic) {
	Object3D::setup();
	maxCapacity = maxInstances;
	instances.reserve(maxInstances);
	glBindVertexArray(b.VAO);
	glGenBuffers(1, &instanceVBO);
	glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
	GLenum usage = isDynamic ? GL_DYNAMIC_DRAW : GL_STATIC_DRAW;
	glBufferData(GL_ARRAY_BUFFER, maxInstances * sizeof(glm::mat4), nullptr, usage);
	size_t vec4Size = sizeof(glm::vec4);
	for (int i = 0; i < 4; i++) {
		GLuint loc = 4 + i;
		glEnableVertexAttribArray(loc);
		glVertexAttribPointer(loc, 4, GL_FLOAT, GL_FALSE, 4 * vec4Size, (void*)(i * vec4Size));
		glVertexAttribDivisor(loc, 1);
	}
}
size_t ObjectInstance::addInstance(const glm::mat4& transform) {
	if (instances.size() >= maxCapacity) {
		Logger::print(Logger::Error, "[ObjectInstance]: Max instances capacity reached");
		return instances.size() - 1;
	}
	instances.push_back(transform);
	isDirty = true;
	return instances.size() - 1;
}
void ObjectInstance::updateInstance(size_t index, const glm::mat4& transform) {
	if (index >= instances.size()) return;
	instances[index] = transform;
	isDirty = true;
}
void ObjectInstance::clearInstances() {
	instances.clear();
	isDirty = true;
}
void ObjectInstance::render(Program* currentProgram, bool isShadowPass) {
	if (currentProgram == nullptr || instances.empty()) return;
	if (isDirty) {
		glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
		glBufferSubData(GL_ARRAY_BUFFER, 0, instances.size() * sizeof(glm::mat4), instances.data());
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		isDirty = false;
	}
	if (isShadowPass) {
		if (shadowUseInstancingLocation == -1) {
			shadowUseInstancingLocation = glGetUniformLocation(currentProgram->getId(), "useInstancing");
		}
		if (shadowUseInstancingLocation != -1) {
			glUniform1i(shadowUseInstancingLocation, 1);
		}
		glDrawElementsInstanced(polygonMode, (GLuint)indexBuffer.size(), GL_UNSIGNED_INT, 0, (GLsizei)instances.size());
		if (shadowUseInstancingLocation != -1) {
			glUniform1i(shadowUseInstancingLocation, 0);
		}
		return;
	}
	GLint useNormalMapLoc = glGetUniformLocation(currentProgram->getId(), "useNormalMap");
	if (useNormalMapLoc != -1) {
		if (normalMap != nullptr) {
			glUniform1i(useNormalMapLoc, 1);
			glActiveTexture(normalMap->getGLType());
			glBindTexture(GL_TEXTURE_2D, normalMap->getTextureId());
			GLint normSampleLoc = glGetUniformLocation(currentProgram->getId(), "normalMapUnit");
			if (normSampleLoc != -1) {
				glUniform1i(normSampleLoc, normalMap->getGLType() - GL_TEXTURE0);
			}
		} else {
			glUniform1i(useNormalMapLoc, 0);
		}
	}
	glActiveTexture(texture->getGLType());
	glBindTexture(GL_TEXTURE_2D, texture->getTextureId());
	if (this->cam->isAutoUpdate()) {
		this->cam->update();
	}
	if (cam->getRenderUtils()->getLighting() != nullptr) {
		cam->getRenderUtils()->getLighting()->bind();
	}
	if (texture->getTextureSample() == -1) {
		Logger::print(Logger::Error, "[ObjectInstance]: texture.texSampleNum is -1");
		return;
	}
	glUniform1i(texture->getTextureSample(), texture->getGLType() - GL_TEXTURE0);
	glDrawElementsInstanced(polygonMode, (GLuint)indexBuffer.size(), GL_UNSIGNED_INT, 0, (GLsizei)instances.size());
	if (useInstancingLocation != -1) {
		glUniform1i(useInstancingLocation, 0);
	}
	if (useInstancingLocation == -1) {
		useInstancingLocation = glGetUniformLocation(currentProgram->getId(), "useInstancing");
	}
	if (useInstancingLocation != -1) {
		glUniform1i(useInstancingLocation, 1);
	}
}
void ObjectInstance::dispose() {
	if (instanceVBO != 0) {
		glDeleteBuffers(1, &instanceVBO);
		instanceVBO = 0;
	}
	Object3D::dispose();
}