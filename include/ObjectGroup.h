#pragma once
#include "Object3D.h"
class ObjectGroup : public Object3D {
public:
	using Object3D::Object3D;
	void build(const std::vector<std::unique_ptr<Object3D>>& objects);
};