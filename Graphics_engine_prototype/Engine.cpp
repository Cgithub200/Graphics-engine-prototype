
#include "Engine.h"
#include "Defines.h"
#include <string>

//object3D::object3D(const std::vector<Triangle>& elements, const Vec3& forwardAngle, const Vec3& topAngle, const Vec3& position, std::string& name) : trianglesbvh(buildBVH(elements)),


Engine::Engine()
    : camera(
        Vec4(1, 0, 0),
        Vec4(0, 1, 0),
        Vec4(-2.0f, 0, 0),
        (float)WIDTH,
        (float)HEIGHT,
        1.0472f,
        1.0f,
        10.0f),
    renderer(sceneManager, camera)
{
}

void Engine::Run(HWND hwnd)
{
    MSG msg = {};
    while (true)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_QUIT)
                break;

            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else
        {
            InvalidateRect(hwnd, NULL, FALSE);
        }
    }
}


void Engine::Render(HWND hwnd)
{
    this->renderer.ClearBuffers();
    this->renderer.ClearPixels(WIDTH, HEIGHT);

    std::vector<Triangle> triangles = this->sceneManager.getVisableTriangles(this->camera.getCameraPosition(), this->camera.getCameraDirection());


    RenderCounter++;
    std::string msg = "RenderCounter: " + std::to_string(RenderCounter) + "\n";
    if (triangles.empty())
    {
        InvalidateRect(hwnd, NULL, FALSE);
        DebugOutput(msg.c_str());
        return;
    }

    if (triangles.size() == 0) return;
    DebugOutput("Here Triangle 1: %.2f %.2f %.2f\n",
        triangles[0].v0_().x(),
        triangles[0].v0_().y(),
        triangles[0].v0_().z());

    this->renderer.CameraViewSpaceTransformation(triangles); // This turned the z component negative for some reason // to do

    if (triangles.size() == 0) return;
    DebugOutput("Here Triangle 2: %.2f %.2f %.2f\n",
        triangles[0].v0_().x(),
        triangles[0].v0_().y(),
        triangles[0].v0_().z());

    this->camera.UpdateProjectionMatrix();

    if (triangles.size() == 0) return;
    DebugOutput("Here Triangle 3: %.2f %.2f %.2f\n",
        triangles[0].v0_().x(),
        triangles[0].v0_().y(),
        triangles[0].v0_().z());

    this->renderer.ApplyProjection(triangles);

    if (triangles.size() == 0) return;
    DebugOutput("Here Triangle 4: %.2f %.2f %.2f\n",
        triangles[0].v0_().x(),
        triangles[0].v0_().y(),
        triangles[0].v0_().z());

    this->renderer.PerspectiveDivide(triangles);

    if (triangles.size() == 0) return;
    DebugOutput("Here Triangle 5: %.2f %.2f %.2f\n",
        triangles[0].v0_().x(),
        triangles[0].v0_().y(),
        triangles[0].v0_().z());

    triangles = this->renderer.ClipTriangles(triangles);

    if (triangles.size() == 0) return;
    DebugOutput("Here Triangle 6: %.2f %.2f %.2f\n",
        triangles[0].v0_().x(),
        triangles[0].v0_().y(),
        triangles[0].v0_().z());

    if (triangles.size() == 0) return;
    DebugOutput("Here Triangle 7: %.2f %.2f %.2f\n",
        triangles[0].v0_().x(),
        triangles[0].v0_().y(),
        triangles[0].v0_().z());

    this->renderer.ScreenSpaceConversion(triangles);

    if (triangles.size() == 0) return;
    DebugOutput("Here Triangle 8: %.2f %.2f %.2f\n",
        triangles[0].v0_().x(),
        triangles[0].v0_().y(),
        triangles[0].v0_().z());

    renderer.UpdatePixelData();
    
    DebugOutput(msg.c_str());
    InvalidateRect(hwnd, NULL, FALSE);
}

void Engine::Initialize() 
{
    // Init object
    std::vector<Triangle> triangles;
    // Front face (z = 0) - Red
    triangles.push_back(Triangle(Vec4(0, 0, 0), Vec4(1, 0, 0), Vec4(0, 1, 0), RGB(255.0f, 0, 0)));
    triangles.push_back(Triangle(Vec4(1, 0, 0), Vec4(1, 1, 0), Vec4(0, 1, 0), RGB(255.0f, 0, 0)));

    // Back face (z = 1) - Green
    triangles.push_back(Triangle(Vec4(0, 0, 1), Vec4(0, 1, 1), Vec4(1, 0, 1), RGB(0, 255.0f, 0)));
    triangles.push_back(Triangle(Vec4(1, 0, 1), Vec4(0, 1, 1), Vec4(1, 1, 1), RGB(0, 255.0f, 0)));

    // Top face (y = 1) - Blue
    triangles.push_back(Triangle(Vec4(0, 1, 0), Vec4(1, 1, 0), Vec4(0, 1, 1), RGB(0, 0, 255.0f)));
    triangles.push_back(Triangle(Vec4(1, 1, 0), Vec4(1, 1, 1), Vec4(0, 1, 1), RGB(0, 0, 255.0f)));

    // Bottom face (y = 0) - Yellow
    triangles.push_back(Triangle(Vec4(0, 0, 0), Vec4(0, 0, 1), Vec4(1, 0, 0), RGB(255.0f, 255.0f, 0)));
    triangles.push_back(Triangle(Vec4(1, 0, 0), Vec4(0, 0, 1), Vec4(1, 0, 1), RGB(255.0f, 255.0f, 0)));

    // Left face (x = 0) - Cyan
    triangles.push_back(Triangle(Vec4(0, 0, 0), Vec4(0, 1, 0), Vec4(0, 0, 1), RGB(0, 255.0f, 255.0f)));
    triangles.push_back(Triangle(Vec4(0, 1, 0), Vec4(0, 1, 1), Vec4(0, 0, 1), RGB(0, 255.0f, 255.0f)));

    // Right face (x = 1) - Magenta
    triangles.push_back(Triangle(Vec4(1, 0, 0), Vec4(1, 0, 1), Vec4(1, 1, 0), RGB(255.0f, 0, 255.0f)));
    triangles.push_back(Triangle(Vec4(1, 1, 0), Vec4(1, 0, 1), Vec4(1, 1, 1), RGB(255.0f, 0, 255.0f)));

    // Object positioning variables
    Vec4 position = Vec4(0.5, 0.4, 0.3);
    Vec4 forwardAngle = Vec4(1, 0, 0);
    Vec4 topAngle = Vec4(0, 0, 1);

    std::string name = "object";
    object3D object1 = object3D(triangles, forwardAngle, topAngle, position, name);

    this->sceneManager.addObject(object1);

    // Init camera
    Vec4 camforward = Vec4(1, 0, 0);
    Vec4 camtop = Vec4(0, 1, 0);
    Vec4 camposition = Vec4(-2.0f, 0, 0);
    this->camera = Camera(camforward, camtop, camposition, (float)WIDTH, (float)HEIGHT, 1.0472f, 1.0f, 10.0f);

    renderer.Initialize(WIDTH, HEIGHT);
}


