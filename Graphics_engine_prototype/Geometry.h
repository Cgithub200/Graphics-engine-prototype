#pragma once

#include <cmath>
#include <vector>
#include "functions.h"

class Vec4 {
private:
	std::vector<float> components;
public:
	// Constructor
	Vec4(float x = 0, float y = 0, float z = 0, float w = 1);

	// Accessors
	float& x();
	float& y();
	float& z();
	float& w();
	const float& x() const;
	const float& y() const;
	const float& z() const;
	const float& w() const;
	const float& GetAtIndex(const int& position) const;

	Vec4 operator+(const Vec4& other_vector) const;

	Vec4 operator-(const Vec4& other_vector) const;

	Vec4 operator*(const Vec4& other_vector) const;

	Vec4 operator/(const Vec4& other_vector) const;

	const Vec4 crossProduct(const Vec4 other_vector) const;

	float dotProduct(const Vec4 otherVector) const;

	float magnitude() const;

	const Vec4 unitVector() const;

	void print3();
	const void print3() const;
	void print();
	const void print() const;

	void homogeneousDivide();

	bool isZero() const;
};

struct colour {
	float r, g, b;
	colour(float r, float g, float b);
};
struct IntersectionPoint {
	Vec4 point;
	float t;
};

struct Matrix4by4 {
	float matrix[4][4];
	Matrix4by4();

	Vec4 multiply(const Vec4& inputVector) const;

	void setTranslation(const Vec4& translationVector);
	void setRotation(const Vec4& right, const Vec4& top, const Vec4& forward);

	Matrix4by4 inverse() const;

	void Set(const Vec4 rows[]);

	void Print();

	Vec4 multiplyDirection(const Vec4& v) const;	
};


struct NullableVector3 {
	float x;
	float y;
	float z;
};