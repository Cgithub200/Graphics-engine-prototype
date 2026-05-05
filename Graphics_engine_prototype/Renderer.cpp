
#include "Renderer.h"

const std::vector<uint32_t> Renderer::GetPixelData() const
{
	return pixels;
}


void Renderer::ClearPixels(int width, int height)
{
	std::fill_n(pixels, width * height, 0xFFFFFFFFu);
}

void Renderer::ClearBuffers() {
	std::fill(flatZBuffer.begin(), flatZBuffer.end(), 1.0f);
	std::fill(flatFrameBuffer.begin(), flatFrameBuffer.end(), RGB(255.0f, 255.0f, 255.0f));
}



void Renderer::Initialize(int width, int height)
{
	pixels.resize(width * height);

	bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bitmapInfo.bmiHeader.biWidth = width;
	bitmapInfo.bmiHeader.biHeight = -height;
	bitmapInfo.bmiHeader.biPlanes = 1;
	bitmapInfo.bmiHeader.biBitCount = 32;
	bitmapInfo.bmiHeader.biCompression = BI_RGB;


	int rows = static_cast<int>(rendererCamera.getScreenHeight());
	int cols = static_cast<int>(rendererCamera.getScreenWidth());
	int flatScreenSize = rows * cols;
	flatZBuffer.resize(flatScreenSize);
	flatFrameBuffer.resize(flatScreenSize);
	ClearBuffers();

#ifdef DISPLAYLOG
	DebugOutput("(%d,%d)\n", cols, rows);
#endif
}


std::vector<Triangle> Renderer::ClipTriangles(const std::vector<Triangle>& viewTriangles) const {
	std::vector<Triangle> clippedTriangles;
	int counter = -1;
	float w = 1;
	for (Triangle triangle : viewTriangles) {
		counter++;
		DebugOutput("triangle %.2f\n", counter);
		std::vector<Vec4> vertexList;



		auto calculateIntersections = [&](const Vec4& vertex1, const Vec4& vertex2, std::vector<IntersectionPoint>& intersectionList, const float w = 1.0f) {
			const float axisPlane[]{ w ,-w };
			for (int axis = 0; axis < 3; axis++) {

				float v1 = vertex1.GetAtIndex(axis);
				float v2 = vertex2.GetAtIndex(axis);
				float denominator = v2 - v1;
				if (denominator != 0.0f) {
					for (float axisT : axisPlane) {
						float t = (axisT - v1) / denominator;
						if (t >= 0.0f && t <= 1.0f) {
							Vec4 intersection = vertex1 + Vec4(t, t, t, t) * (vertex2 - vertex1);
							if ((intersection.x() >= -w && intersection.x() <= w) &&
								(intersection.y() >= -w && intersection.y() <= w) &&
								(intersection.z() >= -w && intersection.z() <= w)) {

								intersectionList.push_back({ intersection, t });
							}
						}
					}
				}
			}

			//Needed to ensure verticies clipping through multiple boundaries are in the correct order
			std::sort(intersectionList.begin(), intersectionList.end(), [](const IntersectionPoint& a, const IntersectionPoint& b) {
				return a.t < b.t;
				});
			};


		auto ClipVertexList = [&vertexList, &triangle, &calculateIntersections, &w](Vec4& vertex1, Vec4& vertex2) {
			if ((vertex1.x() >= -w && vertex1.x() <= w) &&
				(vertex1.y() >= -w && vertex1.y() <= w) &&
				(vertex1.z() >= -w && vertex1.z() <= w)) {
				vertexList.push_back(vertex1);
			}
			std::vector<IntersectionPoint> intersectionList;
			calculateIntersections(vertex1, vertex2, intersectionList, w);

			for (const auto& intersection : intersectionList) {
				vertexList.push_back(intersection.point);
			}

			};
		auto countIntersections = [&](const Vec4& point, float w) -> int {
			int intersectionCount = 0;

			for (int axis = 0; axis < 3; axis++) {
				const float& axisValue = point.GetAtIndex(axis);

				if ((axisValue == -w || axisValue == w)) {
					intersectionCount++;
				}

			}
			return intersectionCount;
			};


		auto getIntersectionPosition = [&](const Vec4& startingPoint, const Vec4& direction, float w) -> Vec4 {
			float tXmin = (direction.x() < 0) ? (-(w + startingPoint.x()) / direction.x()) : (w - startingPoint.x()) / direction.x();
			float tYmin = (direction.y() < 0) ? (-(w + startingPoint.y()) / direction.y()) : (w - startingPoint.y()) / direction.y();
			float tZmin = (direction.z() < 0) ? (-(w + startingPoint.z()) / direction.z()) : (w - startingPoint.z()) / direction.z();

			// Get the minimum positive t
			float t = 9999.0f; // Start with a large number

			if (tXmin >= 0) t = myMin(t, tXmin);
			if (tYmin >= 0) t = myMin(t, tYmin);
			if (tZmin >= 0) t = myMin(t, tZmin);

			// If t is still max, it means no intersection within bounds
			if (t == 9999.0f) {
				return startingPoint; // or handle as needed
			}

			// Calculate the new position
			Vec4 intersectionPosition = startingPoint + Vec4(t, t, t, t) * direction;
			return intersectionPosition;
			};


		auto FindCorner = [&](Vec4& startPosition, Vec4& vertex1, Vec4& vertex2) {
			Vec4 direction = startPosition - vertex1;
			Vec4 response1 = getIntersectionPosition(startPosition, direction, w);
			int response1BoundaryCounter = countIntersections(response1, w);

			direction = startPosition - vertex2;
			Vec4 response2 = getIntersectionPosition(startPosition, direction, w);
			int response2BoundaryCounter = countIntersections(response2, w);

#ifdef DISPLAYLOG
			DebugOutput("response %d : %d\n", response1BoundaryCounter, response2BoundaryCounter);
#endif
			response1.print3();
			response2.print3();
			if (response1BoundaryCounter > response2BoundaryCounter) {
				return response1;
			}
			else {
				return response2;
			}

			};


		ClipVertexList(triangle.v0_(), triangle.v1_());

		ClipVertexList(triangle.v1_(), triangle.v2_());

		ClipVertexList(triangle.v2_(), triangle.v0_());

		if (vertexList.size() == 2) {
			Vec4 midpoint = (vertexList[0] + vertexList[1]) / Vec4(2, 2, 2, 2);
			Vec4 direction = vertexList[1] - vertexList[0];

			std::vector<IntersectionPoint> intersectionList;
			if (direction.crossProduct(triangle.v0_() - triangle.v1_()).isZero()) {
				calculateIntersections(midpoint, triangle.v2_(), intersectionList, w);


			}
			else if (direction.crossProduct(triangle.v1_() - triangle.v2_()).isZero()) {
				calculateIntersections(midpoint, triangle.v0_(), intersectionList, w);


			}
			else if (direction.crossProduct(triangle.v2_() - triangle.v0_()).isZero()) {
				calculateIntersections(midpoint, triangle.v1_(), intersectionList, w);

			}

			if (intersectionList.empty())
			{
				continue;
			}

			vertexList.push_back(FindCorner(intersectionList[0].point, vertexList[0], vertexList[1]));
#ifdef DISPLAYLOG
			DebugOutput("intersectionList count %d\n", intersectionList.size());
			DebugOutput("vertexList count %d\n", vertexList.size());
#endif
			intersectionList[0].point.print3();
			vertexList[0].print3();
			vertexList[1].print3();

		}

		for (Vec4 vertex : vertexList) {
			vertex.print3();
		}

		AssembleTriangles(vertexList, clippedTriangles, triangle.getFlatShadeColour());

	}
	return clippedTriangles;
}

bool Renderer::areCollinear(const Vec4& V1, const Vec4& V2, const Vec4& V3, const Vec4& V4) {
	Vec4 A = V2 - V1;
	Vec4 B = V4 - V3;
	Vec4 crossProduct = A * B;
	// If the cross product is the zero vector, the vectors are collinear
	return crossProduct.isZero();
}

void Renderer::AssembleTriangles(std::vector<Vec4>& vertexVector, std::vector<Triangle>& clippedTriangles, const unsigned int pairentColour) {

	// handles situations where vertexs cant be divided by 3 excluding 3 itself
	if (vertexVector.size() > 3 && vertexVector.size() % 2 != 0) {
		vertexVector.push_back(vertexVector[0]);
	}

	std::vector<Vec4> partialTriangle;
	int i = 0;
	while (i + 2 < vertexVector.size()) {
		DebugOutput("assemble range (%d,%d,%d)\n", i, i + 2, vertexVector.size());
		Vec4& firstVertex = vertexVector[i];
		Vec4& secondVertex = vertexVector[i + 1];
		Vec4& thirdVertex = vertexVector[i + 2];

		Triangle newTriangle = Triangle(firstVertex, secondVertex, thirdVertex, pairentColour);
		partialTriangle.push_back(newTriangle.v0_());
		clippedTriangles.push_back(newTriangle);
		i += 2;
	}

	while (i < vertexVector.size()) {
		partialTriangle.push_back(vertexVector[i]);
		i++;
	}

	DebugOutput("partialTriangle.size() (%d)\n", partialTriangle.size());
	for (Vec4 vector : partialTriangle) {
		vector.print3();
	}

	if (partialTriangle.size() >= 3) {
		AssembleTriangles(partialTriangle, clippedTriangles, pairentColour);
	}
};

void Renderer::ApplyProjection(std::vector<Triangle>& triangles)
{
	const Matrix4by4& proj = rendererCamera.getProjectionMatrix();

	for (Triangle& triangle : triangles)
	{
		triangle.v0_() = proj.multiply(triangle.v0_());
		triangle.v1_() = proj.multiply(triangle.v1_());
		triangle.v2_() = proj.multiply(triangle.v2_());
	}
}

void Renderer::UpdatePixelData() {
	std::copy(flatFrameBuffer.begin(), flatFrameBuffer.end(), pixels);
}

void Renderer::CameraViewSpaceTransformation(std::vector<Triangle>& viewTriangles)
{
	const Matrix4by4& viewMatrix = rendererCamera.getinversetransformationMatrix();

	for (Triangle& triangle : viewTriangles)
	{
		triangle.v0_() = viewMatrix.multiply(triangle.v0_());
		triangle.v1_() = viewMatrix.multiply(triangle.v1_());
		triangle.v2_() = viewMatrix.multiply(triangle.v2_());
	}
}

void Renderer::updatePerspectiveProjectionMatrix() {

	DebugOutput("sdf %.2f : %.2f\n", rendererCamera.getScreenHeight(), rendererCamera.getaspectRatio());;

	float& aspectRatio = rendererCamera.getaspectRatio();
	float& fov = rendererCamera.getcameraFov();
	float& znearPlane = rendererCamera.getclosePlaneDistance();
	float& zfarPlane = rendererCamera.getdistantPlaneDistance();
	float n = 1.0f / std::tan(fov / 2.0f);


	float zRange = znearPlane - zfarPlane;
	float a = (-zfarPlane - znearPlane) / zRange;
	float b = (2 * zfarPlane * znearPlane) / zRange;

	Vec4 rows[] = {
		Vec4(n / aspectRatio, 0, 0, 0),
		Vec4(0, n, 0, 0),
		Vec4(0, 0, a, 1),
		Vec4(0, 0, b, 0)
	};

	perspectiveProjectionMatrix.Set(rows);
}

void Renderer::PerspectiveDivide(std::vector<Triangle>& triangles)
{
	for (Triangle& triangle : triangles)
	{
		auto divide = [](Vec4& v)
			{
				v.x() /= v.w();
				v.y() /= v.w();
				v.z() /= v.w();
			};

		divide(triangle.v0_());
		divide(triangle.v1_());
		divide(triangle.v2_());
	}
}


void Renderer::setZBufferValue(int row, int column, float value) {
	int flatIndex = column * WIDTH + row;
    if (flatIndex < flatZBuffer.size()) {
        flatZBuffer[flatIndex] = value;
    }
}

float Renderer::getZBufferValue(int row, int column) const {
	int flatIndex = column * WIDTH + row;
    if (flatIndex < flatZBuffer.size()) {
        return flatZBuffer[flatIndex];
    }
    return -1.0f;
}

int Renderer::getFrameBufferValue(int row, int column) {
	int flatIndex = column * WIDTH + row;
    if (flatIndex < flatFrameBuffer.size()) {
        return flatFrameBuffer[flatIndex];
    }
}

void Renderer::setFrameBufferValue(int row, int column, int value) {
	int flatIndex = column * WIDTH + row;
    if (flatIndex < flatZBuffer.size()) {
        flatZBuffer[flatIndex] = value;
    }
}

void Renderer::updateBuffers(int frameColour, int& x, int& y, float& z) {
	int flatIndex = y * WIDTH + x;
    if (flatZBuffer[flatIndex] > z) {
		flatZBuffer[flatIndex] = z;
        flatFrameBuffer[flatIndex] = frameColour;
    }
}



void Renderer::ScreenSpaceConversion(std::vector<Triangle>& viewTriangles) {

	auto VertexToScreenSpace = [](Vec4& vertex, float screenWidth, float screenHeight) {
		vertex.x() = ((vertex.x() + 1.0f) / 2) * (screenWidth - 1);
		vertex.y() = (1 - ((vertex.y() + 1.0f) / 2)) * (screenHeight - 1);
		vertex.z() = (vertex.z() + 1) / 2;
		};
	for (Triangle& triangle : viewTriangles) {
		VertexToScreenSpace(triangle.v0_(), rendererCamera.getScreenWidth(), rendererCamera.getScreenHeight());
		VertexToScreenSpace(triangle.v1_(), rendererCamera.getScreenWidth(), rendererCamera.getScreenHeight());
		VertexToScreenSpace(triangle.v2_(), rendererCamera.getScreenWidth(), rendererCamera.getScreenHeight());
	}

	auto CalculateBarycentricZValue = [](const Vec4& vertex, Triangle& triangle) -> float {
		float fullArea = triangle.get2dArea();

		float subTriangleWeight1 = Triangle(vertex, triangle.v1_(), triangle.v2_()).get2dArea() / fullArea;
		float subTriangleWeight2 = Triangle(vertex, triangle.v0_(), triangle.v2_()).get2dArea() / fullArea;
		float subTriangleWeight3 = Triangle(vertex, triangle.v0_(), triangle.v1_()).get2dArea() / fullArea;

		if (subTriangleWeight1 < 0.0f || subTriangleWeight2 < 0.0f || subTriangleWeight3 < 0.0f) {
			return -1.0f;
		};
		return (subTriangleWeight1 * triangle.v0_().z()) + (subTriangleWeight2 * triangle.v1_().z()) + (subTriangleWeight3 * triangle.v2_().z());

		};

	auto clipPixelAgainstTriangle = [](const Vec4& vertex1, const Vec4& vertex2, const Vec4& point) {
		return (point.x() - vertex1.x()) * (vertex2.y() - vertex1.y()) - (point.y() - vertex1.y()) * (vertex2.x() - vertex1.x());
		};


#ifdef DISPLAYLOG
	DebugOutput("Pre screen space conversion\n");
#endif

	for (Triangle& triangle : viewTriangles) {
#ifdef DISPLAYLOG
		triangle.DebugPrintTriangle();
#endif

		BoundingBox triangleBBX;

		triangleBBX.bboxVerticesExpand(triangle);

		// Windows api interference with stdmax disabiled macro expansion
		int minX = (std::max)(0, static_cast<int>(std::floor(triangleBBX.minX)));
		int maxX = (std::min)(WIDTH - 1, static_cast<int>(std::ceil(triangleBBX.maxX)));

		int minY = (std::max)(0, static_cast<int>(std::floor(triangleBBX.minY)));
		int maxY = (std::min)(HEIGHT - 1, static_cast<int>(std::ceil(triangleBBX.maxY)));

		for (int x = minX; x <= maxX; x++) {
			for (int y = minY; y <= maxY; y++) {
				int flatIndex = y * WIDTH + x;

				if (flatIndex <= 0 || flatIndex >= flatZBuffer.size())
				{
					continue;
				}

				if (triangleBBX.minZ >= flatZBuffer[flatIndex]) { // Helps ignore objects hidden behind others
					continue;
				}


				float w0 = clipPixelAgainstTriangle(triangle.v0_(), triangle.v1_(), Vec4(x, y));
				float w1 = clipPixelAgainstTriangle(triangle.v1_(), triangle.v2_(), Vec4(x, y));
				float w2 = clipPixelAgainstTriangle(triangle.v2_(), triangle.v0_(), Vec4(x, y));

				if (w0 >= 0 && w1 >= 0 && w2 >= 0) {

					float z = CalculateBarycentricZValue(Vec4((float)x, (float)y), triangle);
					if (z >= 0 && z <= 1) {
						updateBuffers(triangle.getFlatShadeColour(), x, y, z);
					}
					int temp = 1;
				}
			}
		}

	}
}