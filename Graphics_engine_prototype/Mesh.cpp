#include "Mesh.h"



Vec4 Triangle::computeFaceNormal(const Vec4& vert0, const Vec4& vert1, const Vec4& vert2) {
	Vec4 p0(vert0.x(), vert0.y(), vert0.z());
	Vec4 p1(vert1.x(), vert1.y(), vert1.z());
	Vec4 p2(vert2.x(), vert2.y(), vert2.z());

	Vec4 edge1 = p1 - p0;
	Vec4 edge2 = p2 - p0;

	Vec4 normal = edge1.crossProduct(edge2) * Vec4(-1, -1, -1);

	return normal.unitVector();
}

Vec4& Triangle::v0_() { return v0; }
Vec4& Triangle::v1_() { return v1; }
Vec4& Triangle::v2_() { return v2; }
Vec4& Triangle::faceNormal_() { return faceNormal; }
Vec4& Triangle::cent() { return centroid; }

const Vec4& Triangle::v0_() const { return v0; }
const Vec4& Triangle::v1_() const { return v1; }
const Vec4& Triangle::v2_() const { return v2; }
const Vec4& Triangle::faceNormal_() const { return faceNormal; }
const Vec4& Triangle::cent() const { return centroid; }
const int Triangle::getFlatShadeColour() const { return flatShade; };

const Vec4 Triangle::computeCentroid(const Vec4& vert0, const Vec4& vert1, const Vec4& vert2) {
	return Vec4((vert0.x() + vert1.x() + vert2.x()) / 3.0f, (vert0.y() + vert1.y() + vert2.y()) / 3.0f, (vert0.z() + vert1.z() + vert2.z()) / 3.0f);
}

float Triangle::getArea() {
	Vec4 a = { v1.x() - v0.x(), v1.y() - v0.y(), v1.z() - v0.z() };
	Vec4 b = { v2.x() - v0.x(), v2.y() - v0.y(), v2.z() - v0.z() };
	Vec4 crossProduct = {
	a.y() * b.z() - a.z() * b.y(),
	a.z() * b.x() - a.x() * b.z(),
	a.x() * b.y() - a.y() * b.x() };
	float magnitude = std::sqrt(crossProduct.x() * crossProduct.x() +
		crossProduct.y() * crossProduct.y() +
		crossProduct.z() * crossProduct.z());
	return magnitude / 2.0f;
};

float Triangle::get2dArea() {
	return std::abs(v0.x() * (v1.y() - v2.y()) + v1.x() * (v2.y() - v0.y()) + v2.x() * (v0.y() - v1.y())) / 2.0f;
};

void Triangle::DebugPrintTriangle()
{
	DebugOutput(
		"Triangle:\n"
		"  v0: (%.3f, %.3f, %.3f, %.3f)\n"
		"  v1: (%.3f, %.3f, %.3f, %.3f)\n"
		"  v2: (%.3f, %.3f, %.3f, %.3f)\n",
		v0.x(), v0.y(), v0.z(), v0.w(),
		v1.x(), v1.y(), v1.z(), v1.w(),
		v2.x(), v2.y(), v2.z(), v2.w()
	);
}


bool BoundingBox::isPointOnNormalSide(const Vec4& other, const Vec4& normal) {
	float d = -(normal.dotProduct(normal));
	return normal.dotProduct(other) + d >= 0;
}





bool BoundingBox::checkIntersection(const Plane& plane) const {
	Vec4 positive, negative;

	// Select extreme points based on plane normal
	positive.x() = (plane.normal.x() >= 0) ? maxX : minX;
	positive.y() = (plane.normal.y() >= 0) ? maxY : minY;
	positive.z() = (plane.normal.z() >= 0) ? maxZ : minZ;

	negative.x() = (plane.normal.x() >= 0) ? minX : maxX;
	negative.y() = (plane.normal.y() >= 0) ? minY : maxY;
	negative.z() = (plane.normal.z() >= 0) ? minZ : maxZ;

	float distPos = plane.normal.dotProduct(positive) + plane.d;
	float distNeg = plane.normal.dotProduct(negative) + plane.d;

	// If both are behind plane no intersection
	if (distPos < 0 && distNeg < 0)
		return false;

	return true;
}


bool BoundingBox::isInFrontOfCamera(const Vec4& camPos, const Vec4& camDir) const {
	Vec4 positive;

	// Furthest point in direction of camera
	positive.x() = (camDir.x() >= 0) ? maxX : minX;
	positive.y() = (camDir.y() >= 0) ? maxY : minY;
	positive.z() = (camDir.z() >= 0) ? maxZ : minZ;

	Vec4 toPoint = positive - camPos;
	return toPoint.dotProduct(camDir) > 0;
}

BoundingBox::BoundingBox() : minX(FLT_MAX), minY(FLT_MAX), minZ(FLT_MAX), maxX(-FLT_MAX), maxY(-FLT_MAX), maxZ(-FLT_MAX) {}

void BoundingBox::bboxFaceNormalExpand(const Triangle& triangle) {
	const float& x = triangle.faceNormal_().x();
	const float& y = triangle.faceNormal_().y();
	const float& z = triangle.faceNormal_().z();

	if (x < minX) minX = x;
	if (y < minY) minY = y;
	if (z < minZ) minZ = z;
	if (x > maxX) maxX = x;
	if (y > maxY) maxY = y;
	if (z > maxZ) maxZ = z;
}
void BoundingBox::bboxVerticesExpand(const Triangle& triangle) {
	auto updateMinMax = [&](const Vec4& vertex) {
		const float& x = vertex.x();
		const float& y = vertex.y();
		const float& z = vertex.z();

		if (x < minX) minX = x;
		if (y < minY) minY = y;
		if (z < minZ) minZ = z;
		if (x > maxX) maxX = x;
		if (y > maxY) maxY = y;
		if (z > maxZ) maxZ = z;

		};
	updateMinMax(triangle.v0_());
	updateMinMax(triangle.v1_());
	updateMinMax(triangle.v2_());
}


std::string BoundingBox::to_string() const {
	char buffer[256];
	snprintf(buffer, sizeof(buffer),
		"BoundingBox(minX: %.2f, minY: %.2f, minZ: %.2f, maxX: %.2f, maxY: %.2f, maxZ: %.2f)",
		minX, minY, minZ, maxX, maxY, maxZ);
	return std::string(buffer);
}

void BoundingBox::print() {
	DebugOutput(
		"Bounding box min: (%.2f, %.2f, %.2f)\n"
		"Bounding box max: (%.2f, %.2f, %.2f)\n",
		minX, minY, minZ, maxX, maxY, maxZ
	);
}
const void BoundingBox::print() const {
	DebugOutput(
		"Bounding box min: (%.2f, %.2f, %.2f)\n"
		"Bounding box max: (%.2f, %.2f, %.2f)\n",
		minX, minY, minZ, maxX, maxY, maxZ
	);
}



BVHNode::BVHNode(const std::vector<Triangle>& elements) : high_x(nullptr), high_y(nullptr), high_z(nullptr), low_x(nullptr), low_y(nullptr), low_z(nullptr), triangles(elements) {
	xMean = 0.0f, yMean = 0.0f, zMean = 0.0f;
	int count = 0;

	for (const Triangle& triangle : elements) {
		bvhboundingBox.bboxFaceNormalExpand(triangle);
		xMean += triangle.faceNormal_().x();
		yMean += triangle.faceNormal_().y();
		zMean += triangle.faceNormal_().z();
		++count;

		char buffer[1024];
		int offset = 0;

		// Print just one string and one variable (e.g., the Mean X value)
		offset += snprintf(buffer + offset, sizeof(buffer) - offset, "triangle.faceNormal.x: %.2f\n", triangle.faceNormal_().x());
		offset += snprintf(buffer + offset, sizeof(buffer) - offset, "triangle.faceNormal.y: %.2f\n", triangle.faceNormal_().y());
		offset += snprintf(buffer + offset, sizeof(buffer) - offset, "triangle.faceNormal.z: %.2f\n", triangle.faceNormal_().z());

		// Output the buffer to debug output
		OutputDebugStringA(buffer);

	}

	xMean /= count;
	yMean /= count;
	zMean /= count;
	OutputDebugStringA("BVHNode method called\n");
}

const std::vector<Triangle> BVHNode::getReleventTriangles(const Vec4 objectSpaceCamPosition,const Vec4 objectSpaceCamDirection)  const {

	Vec4 normal = objectSpaceCamDirection.unitVector();
	float d = -normal.dotProduct(objectSpaceCamPosition);
	Plane plane{ normal, d };

	if (bvhboundingBox.isInFrontOfCamera(objectSpaceCamPosition, objectSpaceCamDirection) and !triangles.empty()) {
		return triangles;
	}

	auto checkAndRecurse = [plane, objectSpaceCamPosition, objectSpaceCamDirection](BVHNode* node) -> const std::vector<Triangle> {
		if (node != nullptr) {
			node->bvhboundingBox.print();
			if (node->bvhboundingBox.isInFrontOfCamera(objectSpaceCamPosition, objectSpaceCamDirection)) {
				return node->getReleventTriangles(objectSpaceCamPosition, objectSpaceCamDirection);
			}
		}
		return std::vector<Triangle>();
		};

	std::vector<Triangle> result = std::vector<Triangle>();

	auto addTriangles = [&](BVHNode* node) {
		const std::vector<Triangle> tempVector = checkAndRecurse(node);

		if (!tempVector.empty())	 result.insert(result.end(), tempVector.begin(), tempVector.end());
		DebugOutput(
			"loop count: %d\n ", tempVector.size()
		);
	};

	addTriangles(high_x);
	addTriangles(high_y);
	addTriangles(high_z);
	addTriangles(low_x);
	addTriangles(low_y);
	addTriangles(low_z);
	return result;
}


float BVHNode::getXMean() const { return xMean; }
float BVHNode::getYMean() const { return yMean; }
float BVHNode::getZMean() const { return zMean; }
BoundingBox& BVHNode::getbvhboundingBox() { return bvhboundingBox; }
const BoundingBox& BVHNode::getbvhboundingBox() const { return bvhboundingBox; }
void BVHNode::setHighX(BVHNode* node) { high_x = node; }
void BVHNode::setHighY(BVHNode* node) { high_y = node; }
void BVHNode::setHighZ(BVHNode* node) { high_z = node; }
void BVHNode::setLowX(BVHNode* node) { low_x = node; }
void BVHNode::setLowY(BVHNode* node) { low_y = node; }
void BVHNode::setLowZ(BVHNode* node) { low_z = node; }

void BVHNode::setXMean(float value) { xMean = value; }
void BVHNode::setYMean(float value) { yMean = value; }
void BVHNode::setZMean(float value) { zMean = value; }
void BVHNode::setbvhboundingBox(BoundingBox value) { bvhboundingBox = value; }

void BVHNode::printDetails() const {
	char buffer[1024];
	int offset = 0;

	offset += snprintf(buffer + offset, sizeof(buffer) - offset, "BoundingBox: %s\n", bvhboundingBox.to_string().c_str());
	offset += snprintf(buffer + offset, sizeof(buffer) - offset, "Mean X: %.2f\n", xMean);
	offset += snprintf(buffer + offset, sizeof(buffer) - offset, "Mean Y: %.2f\n", yMean);
	offset += snprintf(buffer + offset, sizeof(buffer) - offset, "Mean Z: %.2f\n", zMean);

	// Print the addresses of the child nodes
	offset += snprintf(buffer + offset, sizeof(buffer) - offset, "High X Node: %p\n", static_cast<void*>(high_x));
	offset += snprintf(buffer + offset, sizeof(buffer) - offset, "High Y Node: %p\n", static_cast<void*>(high_y));
	offset += snprintf(buffer + offset, sizeof(buffer) - offset, "High Z Node: %p\n", static_cast<void*>(high_z));
	offset += snprintf(buffer + offset, sizeof(buffer) - offset, "Low X Node: %p\n", static_cast<void*>(low_x));
	offset += snprintf(buffer + offset, sizeof(buffer) - offset, "Low Y Node: %p\n", static_cast<void*>(low_y));
	offset += snprintf(buffer + offset, sizeof(buffer) - offset, "Low Z Node: %p\n", static_cast<void*>(low_z));

	// Print triangles count
	offset += snprintf(buffer + offset, sizeof(buffer) - offset, "Number of Triangles: %zu\n", triangles.size());

	// Output the buffer to debug output
	//OutputDebugStringA("printDetails method called\n");
	OutputDebugStringA(buffer);
}