#include "ObjectGroup.h"
#include <cfloat>
void ObjectGroup::build(const std::vector<std::unique_ptr<Object3D>>& objects) {
	if (objects.empty()) return;
	vertexBuffer.clear();
	texBuffer.clear();
	normalBuffer.clear();
	indexBuffer.clear();
	size_t totalVertices = 0, totalTex = 0, totalNormals = 0, totalIndices = 0;
	for (const auto& obj : objects) {
		if (obj == nullptr) continue;
		totalVertices += obj->vertexBuffer.size();
		totalTex += obj->texBuffer.size();
		totalNormals += obj->normalBuffer.size();
		totalIndices += obj->indexBuffer.size();
	}
	vertexBuffer.reserve(totalVertices);
	texBuffer.reserve(totalTex);
	normalBuffer.reserve(totalNormals);
	indexBuffer.reserve(totalIndices);
	GLuint vertexOffset = 0;
	glm::vec3 minBounds(FLT_MAX);
	glm::vec3 maxBounds(-FLT_MAX);
	for (const auto& obj : objects) {
		if (obj == nullptr) continue;
		glm::mat4 modelMat = obj->getModelMatrix().values;
		glm::mat3 normalMat = glm::transpose(glm::inverse(glm::mat3(modelMat)));
		size_t numVertices = obj->vertexBuffer.size() / 3;
		for (size_t i = 0; i < numVertices; i++) {
			glm::vec4 pos(obj->vertexBuffer[i * 3], obj->vertexBuffer[i * 3 + 1], obj->vertexBuffer[i * 3 + 2], 1.0f);
			glm::vec4 transformedPos = modelMat * pos;
			vertexBuffer.push_back(transformedPos.x);
			vertexBuffer.push_back(transformedPos.y);
			vertexBuffer.push_back(transformedPos.z);
			minBounds = glm::min(minBounds, glm::vec3(transformedPos));
			maxBounds = glm::max(maxBounds, glm::vec3(transformedPos));
			if (!obj->normalBuffer.empty()) {
				glm::vec3 norm(obj->normalBuffer[i * 3], obj->normalBuffer[i * 3 + 1], obj->normalBuffer[i * 3 + 2]);
				glm::vec3 transformedNorm = glm::normalize(normalMat * norm);
				normalBuffer.push_back(transformedNorm.x);
				normalBuffer.push_back(transformedNorm.y);
				normalBuffer.push_back(transformedNorm.z);
			}
		}
		texBuffer.insert(texBuffer.end(), obj->texBuffer.begin(), obj->texBuffer.end());
		for (GLuint idx : obj->indexBuffer) {
			indexBuffer.push_back(idx + vertexOffset);
		}
		vertexOffset += static_cast<GLuint>(numVertices);
	}
	setBounds(BoundingBox(Vector3(minBounds.x, minBounds.y, minBounds.z), Vector3(maxBounds.x, maxBounds.y, maxBounds.z)));
	model.values = glm::mat4(1.0f);
	setup();
}