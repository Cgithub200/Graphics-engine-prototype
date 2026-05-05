#pragma once
#include "Object3D.h"
// This is meant to handle the whole world space
class SceneManager {
private:
    std::vector<object3D> objects;
public:
    SceneManager();
    void addObject(const object3D& object);
    void removeObject(const std::string& name);
    void update();
    void render();

    std::vector<Triangle> getVisableTriangles(Vec4 worldCamVec, Vec4 worldCamDirection);
};


