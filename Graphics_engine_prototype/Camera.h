#pragma once

#include "Geometry.h"
class Camera {
private:
	Vec4 cameraDirection;
	Vec4 cameraTopAngle;
	Vec4 cameraRightAngle;
	Vec4 cameraPosition;
	Matrix4by4 transformationMatrix;
	Matrix4by4 inversetransformationMatrix;
	float screenWidth, screenHeight;
	float cameraFov;
	float aspectRatio; // This is just viewport width/height
	float closePlaneDistance, distantPlaneDistance;

	Matrix4by4 projectionMatrix;
public:

	Camera(const Vec4& forwardAngle, const  Vec4& topAngle, const  Vec4& worldPosition, float screenWidth, float screenHeight,
		float fov = 1.0472f, float cPlane = 0.1f, float fPlane = 10.0f);
	Vec4& getCameraDirection();
	const Vec4& getCameraDirection() const;

	Vec4& getCameraPosition();
	const Vec4& getCameraPosition() const;

	float& getcameraFov();
	const float& getcameraFov() const;
	float& getclosePlaneDistance();
	const float& getclosePlaneDistance() const;
	float& getdistantPlaneDistance();
	const float& getdistantPlaneDistance() const;
	float& getaspectRatio();
	const float& getaspectRatio() const;

	float& getScreenWidth();
	const float& getScreenWidth() const;
	float& getScreenHeight();
	const float& getScreenHeight() const;

	Matrix4by4& gettransformationMatrix();
	const Matrix4by4& gettransformationMatrix() const;
	Matrix4by4& getinversetransformationMatrix();
	const Matrix4by4& getinversetransformationMatrix() const;

	void MoveForward(float amount);
	void MoveBackward(float amount);

	void RotateYaw(float angle);
	void RotatePitch(float angle);

	void Normalize(Vec4& v);
	void UpdateVectors();

	Matrix4by4& getProjectionMatrix() { return projectionMatrix; }
	const Matrix4by4& getProjectionMatrix() const { return projectionMatrix; }

	void UpdateMatrices();

	void UpdateProjectionMatrix()
	{
		float f = 1.0f / tan(cameraFov * 0.5f);
		float nearPlane = closePlaneDistance;
		float farPlane = distantPlaneDistance;

		projectionMatrix = Matrix4by4(); // assume identity or zero init

		projectionMatrix.matrix[0][0] = f / aspectRatio;
		projectionMatrix.matrix[1][1] = f;

		projectionMatrix.matrix[2][2] = (farPlane + nearPlane) / (nearPlane - farPlane);
		projectionMatrix.matrix[2][3] = (2 * farPlane * nearPlane) / (nearPlane - farPlane);

		projectionMatrix.matrix[3][2] = -1.0f;
		projectionMatrix.matrix[3][3] = 0.0f;
	}
};