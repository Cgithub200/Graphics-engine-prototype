#pragma once
#include <algorithm>
#include <stack>
#include "SceneManager.h"
#include "Camera.h"
#include "Defines.h"
#include <algorithm>
#include <cmath>
class Renderer {
private:


	SceneManager& rendererSceneManager;
	Camera& rendererCamera;

	Matrix4by4 perspectiveProjectionMatrix;

	std::vector<float> flatZBuffer;
	std::vector<unsigned int> flatFrameBuffer;

	std::vector<uint32_t> pixels;
	BITMAPINFO bitmapInfo{};

	
public:
	Renderer(SceneManager& sceneManager, Camera& camera)
		: rendererSceneManager(sceneManager), rendererCamera(camera),
		flatZBuffer((int)camera.getScreenWidth()* (int)camera.getScreenHeight(), 2.0f),
		flatFrameBuffer((int)camera.getScreenWidth()* (int)camera.getScreenHeight(), 0) 
	{

		// Setup bitmap info
		bitmapInfo.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
		bitmapInfo.bmiHeader.biWidth = WIDTH;
		bitmapInfo.bmiHeader.biHeight = -HEIGHT; // negative = top-down bitmap
		bitmapInfo.bmiHeader.biPlanes = 1;
		bitmapInfo.bmiHeader.biBitCount = 32;
		bitmapInfo.bmiHeader.biCompression = BI_RGB;

		updatePerspectiveProjectionMatrix();

	}

	const std::vector<uint32_t> GetPixelData() const;

	void UpdatePixelData();


	BITMAPINFO* GetBitmapInfo()
	{
		return &bitmapInfo;
	}

	void setZBufferValue(int row, int column, float value);

	float getZBufferValue(int row, int column) const;


	void setFrameBufferValue(int row, int column, int value);

	int getFrameBufferValue(int row, int column);

	void PerspectiveDivide(std::vector<Triangle>& triangles);

	void updatePerspectiveProjectionMatrix();

	void CameraViewSpaceTransformation(std::vector<Triangle>& viewTriangles);

	void ApplyProjection(std::vector<Triangle>& triangles);


	void AssembleTriangles(std::vector<Vec4>& vertexVector, std::vector<Triangle>& clippedTriangles, const unsigned int pairentColour);



	bool areCollinear(const Vec4& V1, const Vec4& V2, const Vec4& V3, const Vec4& V4);

	std::vector<Triangle> ClipTriangles(const std::vector<Triangle>& viewTriangles) const;
	
	void ClearBuffers();

	void updateBuffers(int frameColour, int& x, int& y, float& z);


	void ScreenSpaceConversion(std::vector<Triangle>& viewTriangles);

	void ClearPixels(int width, int height);

	void Initialize(int width, int height);
};
