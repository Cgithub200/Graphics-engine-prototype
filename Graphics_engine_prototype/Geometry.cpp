
#include <cmath>
#include <vector>
#include "Geometry.h"
#include "functions.h"

Vec4::Vec4(float x, float y, float z , float w) : components{ x,y,z,w } {}   // The second {} is the body of the constructor but doing it this
//way is more efficient since components isnt initialized with default values before the new ones

float& Vec4::x() { return components[0]; }
float& Vec4::y() { return components[1]; }
float& Vec4::z() { return components[2]; }
float& Vec4::w() { return components[3]; }

const float& Vec4::x() const { return components[0]; } // Returns constant refrences to vector preventing modification
const float& Vec4::y() const { return components[1]; }
const float& Vec4::z() const { return components[2]; }
const float& Vec4::w() const { return components[3]; }

const float& Vec4::GetAtIndex(const int& position) const { return components[position]; };

Vec4 Vec4::operator+(const Vec4& other_vector) const {   // const prevents unwanted modification effecting the state in latter calculations
	return Vec4(x() + other_vector.x(), y() + other_vector.y(), z() + other_vector.z(), w() + other_vector.w());
}

Vec4 Vec4::operator-(const Vec4& other_vector) const {
	return Vec4(x() - other_vector.x(), y() - other_vector.y(), z() - other_vector.z(), w() - other_vector.w());
}

Vec4 Vec4::operator*(const Vec4& other_vector) const {
	return Vec4(x() * other_vector.x(), y() * other_vector.y(), z() * other_vector.z(), w() * other_vector.w());
}

Vec4 Vec4::operator/(const Vec4& other_vector) const {
	return Vec4(x() / other_vector.x(), y() / other_vector.y(), z() / other_vector.z(), w() / other_vector.w());
}


const Vec4 Vec4::crossProduct(const Vec4 other_vector) const {
	return Vec4(
		y() * other_vector.z() - z() * other_vector.y(),
		z() * other_vector.x() - x() * other_vector.z(),
		x() * other_vector.y() - y() * other_vector.x(),
		0.0f
	);
}

float Vec4::dotProduct(const Vec4 otherVector) const {
	return x() * otherVector.x() + y() * otherVector.y() + z() * otherVector.z();
}

float Vec4::magnitude() const {
	return std::sqrt(x() * x() + y() * y() + z() * z());
}

const Vec4 Vec4::unitVector() const {
	float myMagnitude = magnitude();

	if (myMagnitude == 0) {
		return Vec4();
	}
	return *this / Vec4(myMagnitude, myMagnitude, myMagnitude);
}
void Vec4::print3() {
	//DebugOutput("Vec3 X: %.2f, Y: %.2f, Z: %.2f \n", x(),y(),z());
	DebugOutput("(%.2f,%.2f,%.2f)\n", x(), y(), z());
}
const void Vec4::print3() const {
	DebugOutput("(%.2f,%.2f,%.2f)\n", x(), y(), z());
}
void Vec4::print() {
	//DebugOutput("Vec3 X: %.2f, Y: %.2f, Z: %.2f \n", x(),y(),z());
	DebugOutput("(%.2f,%.2f,%.2f,%.2f)\n", x(), y(), z(), w());
}
const void Vec4::print() const {
	DebugOutput("(%.2f,%.2f,%.2f,%.2f)\n", x(), y(), z(), w());
}

// Ensures that distant objects are smaller
void Vec4::homogeneousDivide() {
	if (w() != 0) { // Likely always true do to clipping space though just a safty net
		x() /= w();
		y() /= w();
		z() /= w();
		w() = 1;
	}
}

bool Vec4::isZero() const {
	float epsilon = 1e-6;
	return (fabs(x()) < epsilon) && (fabs(y()) < epsilon) && (fabs(z()) < epsilon);
}

colour::colour(float r = 0.0f, float g = 0.0f, float b = 0.0f) : r(r), g(g), b(b) {}

Matrix4by4::Matrix4by4() {// Sets to identity matrix
	for (int row = 0; row < 4; row++) {
		for (int column = 0; column < 4; column++) {
			matrix[row][column] = (row == column);
		}
	}
}

Vec4 Matrix4by4::multiply(const Vec4& inputVector) const {
	Vec4 result;

	result.x() = matrix[0][0] * inputVector.x() + matrix[0][1] * inputVector.y() + matrix[0][2] * inputVector.z() + matrix[0][3];
	result.y() = matrix[1][0] * inputVector.x() + matrix[1][1] * inputVector.y() + matrix[1][2] * inputVector.z() + matrix[1][3];
	result.z() = matrix[2][0] * inputVector.x() + matrix[2][1] * inputVector.y() + matrix[2][2] * inputVector.z() + matrix[2][3];
	result.w() = matrix[3][0] * inputVector.x() + matrix[3][1] * inputVector.y() + matrix[3][2] * inputVector.z() + matrix[3][3];

	//float w_out = matrix[3][0] * inputVector.x() + matrix[3][1] * inputVector.y() + matrix[3][2] * inputVector.z() + matrix[3][3] * w;

	return result;
}

Vec4 Matrix4by4::multiplyDirection(const Vec4& v) const {
	return Vec4(
		matrix[0][0] * v.x() + matrix[0][1] * v.y() + matrix[0][2] * v.z(),
		matrix[1][0] * v.x() + matrix[1][1] * v.y() + matrix[1][2] * v.z(),
		matrix[2][0] * v.x() + matrix[2][1] * v.y() + matrix[2][2] * v.z(),
		0.0f
	);
}


void Matrix4by4::setTranslation(const Vec4& translationVector) {
	matrix[0][3] = translationVector.x();
	matrix[1][3] = translationVector.y();
	matrix[2][3] = translationVector.z();
}
void Matrix4by4::setRotation(const Vec4& right, const Vec4& top, const Vec4& forward) {
	matrix[0][0] = right.x(); matrix[0][1] = right.y(); matrix[0][2] = right.z();
	matrix[1][0] = top.x();   matrix[1][1] = top.y();   matrix[1][2] = top.z();
	matrix[2][0] = forward.x(); matrix[2][1] = forward.y(); matrix[2][2] = forward.z();
}

void Matrix4by4::Set(const Vec4 rows[]) {

	for (int i = 0; i < 4; i++) {
		matrix[i][0] = rows[i].x();
		matrix[i][1] = rows[i].y();
		matrix[i][2] = rows[i].z();
		matrix[i][3] = rows[i].w();
	}
}

void Matrix4by4::Print() {
	DebugOutput("\n");
	for (int i = 0; i < 4; i++) {
		DebugOutput("(%.2f,%.2f,%.2f,%.2f)\n", matrix[i][0], matrix[i][1], matrix[i][2], matrix[i][3]);
	}
	DebugOutput("\n");
}

Matrix4by4 Matrix4by4::inverse() const {
	Matrix4by4 inv;

	// Transpose the upper 3x3 rotation part (inverse of rotation matrix)
	for (int row = 0; row < 3; ++row) {
		for (int col = 0; col < 3; ++col) {
			inv.matrix[row][col] = matrix[col][row];  // Transpose rotation
		}
	}

	// Compute the inverse translation
	inv.matrix[0][3] = -(inv.matrix[0][0] * matrix[0][3] + inv.matrix[0][1] * matrix[1][3] + inv.matrix[0][2] * matrix[2][3]);
	inv.matrix[1][3] = -(inv.matrix[1][0] * matrix[0][3] + inv.matrix[1][1] * matrix[1][3] + inv.matrix[1][2] * matrix[2][3]);
	inv.matrix[2][3] = -(inv.matrix[2][0] * matrix[0][3] + inv.matrix[2][1] * matrix[1][3] + inv.matrix[2][2] * matrix[2][3]);

	// The last row remains [0, 0, 0, 1]
	inv.matrix[3][0] = 0.0f;
	inv.matrix[3][1] = 0.0f;
	inv.matrix[3][2] = 0.0f;
	inv.matrix[3][3] = 1.0f;

	return inv;
}

