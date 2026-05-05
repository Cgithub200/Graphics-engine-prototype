#include <cmath>
#include <vector>
#include "Object3d.h"
//#include "functions.h"





object3D::object3D(const std::vector<Triangle>& elements,
	const Vec4& forwardAngle,
	const Vec4& topAngle,
	const Vec4& position,
	const std::string& name)
	: trianglesbvh(buildBVH(elements)),
	worldPosition(position),
	objectForwardAngle(forwardAngle.unitVector()),
	objectName(name)
{
	if (trianglesbvh) {
		objboundingBox = trianglesbvh->getbvhboundingBox();
	}

	objectRightAngle = forwardAngle.crossProduct(topAngle).unitVector();
	objectTopAngle = objectRightAngle.crossProduct(forwardAngle).unitVector();

	transformationMatrix.setRotation(objectRightAngle, objectTopAngle, objectForwardAngle);
	transformationMatrix.setTranslation(worldPosition);
	inversetransformationMatrix = transformationMatrix.inverse();
}

BVHNode* object3D::buildBVH(std::vector<Triangle> triangles) {

	OutputDebugStringA("buildBVH method called\n");
	DebugOutput("triangles.size: %d\n", triangles.size());

	if (triangles.size() == 0) {
		return nullptr;
	}
	if (triangles.size() <= 2) {   //
		BVHNode* node = new BVHNode(triangles);
		OutputDebugStringA("triangles.size() <= 2\n");
		node->printDetails();
		return node;
	}
	
	BVHNode* node = new BVHNode({});

	node->setbvhboundingBox(BoundingBox());

	std::vector<Triangle> high_x;
	std::vector<Triangle> high_y;
	std::vector<Triangle> high_z;
	std::vector<Triangle> low_x;
	std::vector<Triangle> low_y;
	std::vector<Triangle> low_z;

	float xMean = 0;
	float yMean = 0;
	float zMean = 0;
	for (size_t i = 0; i < triangles.size(); ++i) {
		const Triangle& triangle = triangles[i];
		xMean += (triangle.faceNormal_().x() - xMean) / (i + 1);
		yMean += (triangle.faceNormal_().y() - yMean) / (i + 1);
		zMean += (triangle.faceNormal_().z() - zMean) / (i + 1);
	}

	node->setXMean(xMean);
	node->setYMean(yMean);
	node->setZMean(zMean);

	for (const Triangle& triangle : triangles) {
		node->getbvhboundingBox().bboxFaceNormalExpand(triangle);
		DebugOutput("triangle.faceNormal.x: %f\n", triangle.faceNormal_().x());
		DebugOutput("triangle.faceNormal.y: %f\n", triangle.faceNormal_().y());
		DebugOutput("triangle.faceNormal.z: %f\n", triangle.faceNormal_().z());
		DebugOutput("xMean: %f\n", xMean);
		float diffx = triangle.faceNormal_().x() - xMean;
		float diffy = triangle.faceNormal_().y() - yMean;
		float diffz = triangle.faceNormal_().z() - zMean;

		float maxDiff = max(std::abs(diffx), max(std::abs(diffy), std::abs(diffz))); // Std conflict with max
		if (maxDiff == std::abs(diffx)) {
			if (diffx > 0) {
				high_x.push_back(triangle);
			}
			else {
				low_x.push_back(triangle);
			}
		}
		else if (maxDiff == std::abs(diffy)) {
			if (diffy > 0) {
				high_y.push_back(triangle);
			}
			else {
				low_y.push_back(triangle);
			}
		}
		else if (maxDiff == std::abs(diffz)) {
			if (diffz > 0) {
				high_z.push_back(triangle);
			}
			else {
				low_z.push_back(triangle);
			}
		}
	}
	OutputDebugStringA("high_x\n");
	node->setHighX(buildBVH(high_x));
	OutputDebugStringA("high_y\n");
	node->setHighY(buildBVH(high_y));
	OutputDebugStringA("high_z\n");
	node->setHighZ(buildBVH(high_z));
	OutputDebugStringA("low_x\n");
	node->setLowX(buildBVH(low_x));
	OutputDebugStringA("low_y\n");
	node->setLowY(buildBVH(low_y));
	OutputDebugStringA("low_z\n");
	node->setLowZ(buildBVH(low_z));

	node->printDetails();
	return node;
}

Vec4& object3D::getworldPosition() { return worldPosition; }
const Vec4& object3D::getworldPosition() const { return worldPosition; }

Vec4& object3D::getobjectAngle() { return objectForwardAngle; }
const Vec4& object3D::getobjectAngle() const { return objectForwardAngle; }

Matrix4by4& object3D::gettransformationMatrix() { return transformationMatrix; }
const Matrix4by4& object3D::gettransformationMatrix() const {return transformationMatrix; }

Matrix4by4& object3D::getinversetransformationMatrix() { return inversetransformationMatrix; }
const Matrix4by4& object3D::getinversetransformationMatrix() const { return inversetransformationMatrix; }

BVHNode* object3D::gettrianglesbvh() { return trianglesbvh; }
const BVHNode* object3D::gettrianglesbvh() const { return trianglesbvh; }



