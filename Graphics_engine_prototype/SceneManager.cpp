#include "SceneManager.h"

SceneManager::SceneManager() {

}

void SceneManager::addObject(const object3D& object) {
	objects.push_back(object);
}

void SceneManager::removeObject(const std::string& name) {

}

void SceneManager::update() {
    // Update logic for each object, e.g., handling animations or transformations
}


std::vector<Triangle> SceneManager::getVisableTriangles(Vec4 worldCamPosition, Vec4 worldCamDirection) {
	std::vector<Triangle> viewTriangles;
	for (const object3D& object : objects) {
		Vec4 objectCamPosition = object.getinversetransformationMatrix().multiply(worldCamPosition);
		Vec4 objectCamDirection = object.getinversetransformationMatrix().multiplyDirection(worldCamDirection);

		std::vector<Triangle> localTriangles = object.gettrianglesbvh()->getReleventTriangles(objectCamPosition, objectCamDirection);
		for (Triangle& triangle : localTriangles) {
			triangle.v0_() = object.gettransformationMatrix().multiply(triangle.v0_());
			triangle.v1_() = object.gettransformationMatrix().multiply(triangle.v1_());
			triangle.v2_() = object.gettransformationMatrix().multiply(triangle.v2_());
		}
		viewTriangles.insert(viewTriangles.end(), localTriangles.begin(), localTriangles.end());
	}
	return viewTriangles;
}

void SceneManager::render() {
    for (const object3D& object : objects) {
        // Call the render method on the object's mesh
        // Pass the object's transformation to the rendering function
    }
}