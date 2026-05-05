

#include "Camera.h"

Camera::Camera(const Vec4& forwardAngle, const  Vec4& topAngle, const  Vec4& worldPosition, float screenW, float screenH,
    float fov, float cPlane, float fPlane)
    : screenWidth(screenW),
    screenHeight(screenH),
    cameraDirection(forwardAngle),
    cameraPosition(worldPosition),
    cameraFov(fov),
    closePlaneDistance(cPlane),
    distantPlaneDistance(fPlane),
    aspectRatio(screenW/ screenH) {

	cameraRightAngle = forwardAngle.crossProduct(topAngle).unitVector();
	cameraTopAngle = cameraRightAngle.crossProduct(forwardAngle).unitVector();
	transformationMatrix.setRotation(cameraRightAngle, cameraTopAngle, forwardAngle);
	transformationMatrix.setTranslation(worldPosition);
	inversetransformationMatrix = transformationMatrix.inverse();
}

void Camera::UpdateMatrices()
{
    Vec4& R = cameraRightAngle;   // Right
    Vec4& U = cameraTopAngle;     // Up
    Vec4& F = cameraDirection;    // Forward
    Vec4& P = cameraPosition;     // Position

    inversetransformationMatrix = Matrix4by4();

    // Rotation part
    inversetransformationMatrix.matrix[0][0] = R.x();
    inversetransformationMatrix.matrix[0][1] = R.y();
    inversetransformationMatrix.matrix[0][2] = R.z();

    inversetransformationMatrix.matrix[1][0] = U.x();
    inversetransformationMatrix.matrix[1][1] = U.y();
    inversetransformationMatrix.matrix[1][2] = U.z();

    inversetransformationMatrix.matrix[2][0] = -F.x();
    inversetransformationMatrix.matrix[2][1] = -F.y();
    inversetransformationMatrix.matrix[2][2] = -F.z();

    inversetransformationMatrix.matrix[0][3] = -R.dotProduct(P);
    inversetransformationMatrix.matrix[1][3] = -U.dotProduct(P);
    inversetransformationMatrix.matrix[2][3] = F.dotProduct(P);

    inversetransformationMatrix.matrix[3][0] = 0;
    inversetransformationMatrix.matrix[3][1] = 0;
    inversetransformationMatrix.matrix[3][2] = 0;
    inversetransformationMatrix.matrix[3][3] = 1;
}

void Camera::MoveForward(float amount)
{
    cameraPosition.x() += cameraDirection.x() * amount;
    cameraPosition.y() += cameraDirection.y() * amount;
    cameraPosition.z() += cameraDirection.z() * amount;
    UpdateVectors();
    UpdateMatrices();
}

void Camera::MoveBackward(float amount)
{
    MoveForward(-amount);
}

void Camera::RotateYaw(float angle)
{
    float cosA = cos(angle);
    float sinA = sin(angle);

    float x = cameraDirection.x();
    float z = cameraDirection.z();

    cameraDirection.x() = x * cosA - z * sinA;
    cameraDirection.z() = x * sinA + z * cosA;
    Normalize(cameraDirection);
    UpdateVectors();
    UpdateMatrices();
}

void Camera::Normalize(Vec4& v)
{
    float length = sqrt(
        v.x() * v.x() +
        v.y() * v.y() +
        v.z() * v.z()
    );

    if (length == 0) return;

    v.x() /= length;
    v.y() /= length;
    v.z() /= length;
}

void Camera::UpdateVectors()
{
    Vec4 worldUp(0, 1, 0, 0);

    cameraRightAngle = cameraDirection.crossProduct(worldUp);
    Normalize(cameraRightAngle);

    cameraTopAngle = cameraRightAngle.crossProduct(cameraDirection);
    Normalize(cameraTopAngle);
}

void Camera::RotatePitch(float angle)
{
    float cosA = cos(angle);
    float sinA = sin(angle);

    float y = cameraDirection.y();
    float z = cameraDirection.z();

    cameraDirection.y() = y * cosA - z * sinA;
    cameraDirection.z() = y * sinA + z * cosA;
    Normalize(cameraDirection);
    UpdateVectors();
    UpdateMatrices();
}

Vec4& Camera::getCameraDirection() { return cameraDirection; }
const Vec4& Camera::getCameraDirection() const { return cameraDirection; }

Vec4& Camera::getCameraPosition() { return cameraPosition; }
const Vec4& Camera::getCameraPosition() const { return cameraPosition; }

float& Camera::getcameraFov() { return cameraFov; }
const float& Camera::getcameraFov() const { return cameraFov; }
float& Camera::getclosePlaneDistance() { return closePlaneDistance; }
const float& Camera::getclosePlaneDistance() const { return closePlaneDistance; }
float& Camera::getdistantPlaneDistance() { return distantPlaneDistance; }
const float& Camera::getdistantPlaneDistance() const { return distantPlaneDistance; }
float& Camera::getaspectRatio() { return aspectRatio; };
const float& Camera::getaspectRatio() const { return aspectRatio; };

float& Camera::getScreenWidth() { return screenWidth; };
const float& Camera::getScreenWidth() const { return screenWidth; };
float& Camera::getScreenHeight() { return screenHeight; };
const float& Camera::getScreenHeight() const { return screenHeight; };

Matrix4by4& Camera::gettransformationMatrix() { return transformationMatrix; };
const Matrix4by4& Camera::gettransformationMatrix() const { return transformationMatrix; };
Matrix4by4& Camera::getinversetransformationMatrix() { return inversetransformationMatrix; };
const Matrix4by4& Camera::getinversetransformationMatrix() const { return inversetransformationMatrix; };

