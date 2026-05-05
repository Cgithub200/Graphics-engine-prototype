#pragma once
#include <cmath>
#include <vector>

#include "Geometry.h"
#include "Mesh.h"
#include "functions.h"


class object3D {
private:
	std::string objectName;
	BoundingBox objboundingBox;
	Vec4 worldPosition;
	Vec4 objectForwardAngle;
	Vec4 objectTopAngle;
	Vec4 objectRightAngle;
	BVHNode* trianglesbvh;
	Matrix4by4 transformationMatrix;
	Matrix4by4 inversetransformationMatrix;

public:

	object3D(const std::vector<Triangle>& elements,
		const Vec4& forwardAngle,
		const Vec4& topAngle,
		const Vec4& position,
		const std::string& name);

	BVHNode* buildBVH(std::vector<Triangle> triangles);

	Vec4& getworldPosition();
	const Vec4& getworldPosition() const;

	Vec4& getobjectAngle();
	const Vec4& getobjectAngle() const;

	Matrix4by4& gettransformationMatrix();
	const Matrix4by4& gettransformationMatrix() const;

	Matrix4by4& getinversetransformationMatrix();
	const Matrix4by4& getinversetransformationMatrix() const;

	BVHNode* gettrianglesbvh();
	const BVHNode* gettrianglesbvh() const;
};



