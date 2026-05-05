#pragma once

#include "Geometry.h"
#include "functions.h"

struct Plane {
	Vec4 normal;
	float d;
};

class Triangle {
private:
	// Should be clockwiese
	Vec4 v0;
	Vec4 v1;
	Vec4 v2;
	Vec4 faceNormal;
	int flatShade;
	Vec4 centroid;
public:
	Triangle(Vec4 vert0, Vec4 vert1, Vec4 vert2, unsigned int shade = RGB(1.0f, 1.0f, 1.0f)) : v0(vert0), v1(vert1), v2(vert2), faceNormal(computeFaceNormal(vert0, vert1, vert2)), centroid(computeCentroid(vert0, vert1, vert2)), flatShade(shade) {}

	Vec4 computeFaceNormal(const Vec4& vert0, const Vec4& vert1, const Vec4& vert2);

	Vec4& v0_();
	Vec4& v1_();
	Vec4& v2_();
	Vec4& faceNormal_();
	Vec4& cent();

	const Vec4& v0_() const;
	const Vec4& v1_() const;
	const Vec4& v2_() const;
	const Vec4& faceNormal_() const;
	const Vec4& cent() const;
	const Vec4 computeCentroid(const Vec4& vert0, const Vec4& vert1, const Vec4& vert2);
	const int getFlatShadeColour() const;


	float getArea();
	float get2dArea();

	void DebugPrintTriangle();
};


struct BoundingBox {
	float minX, minY, minZ;
	float maxX, maxY, maxZ;

	bool isPointOnNormalSide(const Vec4& other, const Vec4& normal);

	bool checkIntersection(const Plane& plane) const;

	bool isInFrontOfCamera(const Vec4& camPos, const Vec4& camDir) const;

	BoundingBox();

	void bboxFaceNormalExpand(const Triangle& triangle);
	void bboxVerticesExpand(const Triangle& triangle);

	std::string to_string() const;

	void print();
	const void print() const;
};
class BVHNode {
private:
	BoundingBox bvhboundingBox;
	BVHNode* high_x;
	BVHNode* high_y;
	BVHNode* high_z;
	BVHNode* low_x;
	BVHNode* low_y;
	BVHNode* low_z;
	const std::vector<Triangle> triangles;  // Used when leaf
	float xMean, yMean, zMean;
public:
	const std::vector<Triangle> getReleventTriangles(const Vec4 objectSpaceCamPosition, const Vec4 objectSpaceCamDirection) const;

	BVHNode(const std::vector<Triangle>& elements);

	float getXMean() const;
	float getYMean() const;
	float getZMean() const;
	BoundingBox& getbvhboundingBox();
	const BoundingBox& getbvhboundingBox() const;
	void setHighX(BVHNode* node);
	void setHighY(BVHNode* node);
	void setHighZ(BVHNode* node);
	void setLowX(BVHNode* node);
	void setLowY(BVHNode* node);
	void setLowZ(BVHNode* node);

	void setXMean(float value);
	void setYMean(float value);
	void setZMean(float value);
	void setbvhboundingBox(BoundingBox value);

	void printDetails() const;
};