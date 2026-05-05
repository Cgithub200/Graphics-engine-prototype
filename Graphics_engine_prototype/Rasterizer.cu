


#include <stdio.h>
#include <iostream>
#include "Mesh.h"
#include "functions.h"



float edgeCheck(const Vec4& vertex1, const Vec4& vertex2, const Vec4& point) {
    return (point.x() - vertex1.x()) * (vertex2.y() - vertex1.y()) -
        (point.y() - vertex1.y()) * (vertex2.x() - vertex1.x());
}

float CalculateBarycentricZValue(const Vec4& vertex, Triangle& triangle) {
    float fullArea = triangle.get2dArea();

    float subTriangleWeight1 = Triangle(vertex, triangle.v1_(), triangle.v2_()).get2dArea() / fullArea;
    float subTriangleWeight2 = Triangle(vertex, triangle.v0_(), triangle.v2_()).get2dArea() / fullArea;
    float subTriangleWeight3 = Triangle(vertex, triangle.v0_(), triangle.v1_()).get2dArea() / fullArea;

    return (subTriangleWeight1 * triangle.v0_().z()) +
        (subTriangleWeight2 * triangle.v1_().z()) +
        (subTriangleWeight3 * triangle.v2_().z());
}

int packColor(int r, int g, int b, int a) {
    return (a << 24) | (r << 16) | (g << 8) | b;
}

int* rasterizeCPU(std::vector<Triangle>& triangles, int screenWidth, int screenHeight) {
    int pixelCount = screenWidth * screenHeight;

    // Allocate buffers
    float* zBuffer = new float[pixelCount];
    int* frameBuffer = new int[pixelCount];

    // Initialize buffers
    for (int i = 0; i < pixelCount; i++) {
        zBuffer[i] = 1.0f;
        frameBuffer[i] = 0;
    }

    // Loop over all pixels
    for (int y = 0; y < screenHeight; y++) {
        for (int x = 0; x < screenWidth; x++) {

            Vec4 pixel(x + 0.5f, y + 0.5f);
            float pixelZValue = 1.0f;
            int pixelColour = 0;

            for (int i = 0; i < triangles.size(); i++) {
                Triangle& triangle = triangles[i];

                float w0 = edgeCheck(triangle.v0_(), triangle.v1_(), Vec4(x, y));
                float w1 = edgeCheck(triangle.v1_(), triangle.v2_(), Vec4(x, y));
                float w2 = edgeCheck(triangle.v2_(), triangle.v0_(), Vec4(x, y));

                if (w0 >= 0 && w1 >= 0 && w2 >= 0) {
                    float z = CalculateBarycentricZValue(pixel, triangle);

                    if (z < pixelZValue) {
                        pixelZValue = z;

                        int r = static_cast<int>(triangle.flatShadeColour().r * 255.0f);
                        int g = static_cast<int>(triangle.flatShadeColour().g * 255.0f);
                        int b = static_cast<int>(triangle.flatShadeColour().b * 255.0f);
                        int a = static_cast<int>(triangle.flatShadeColour().a * 255.0f);

                        pixelColour = packColor(r, g, b, a);
                    }
                }
            }

            if (pixelZValue < 1.0f) {
                int pixelIdx = y * screenWidth + x;
                zBuffer[pixelIdx] = pixelZValue;
                frameBuffer[pixelIdx] = pixelColour;
            }
        }
    }

    delete[] zBuffer;
    return frameBuffer;
}

