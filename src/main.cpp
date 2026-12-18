#include <raylib.h>
#include <raymath.h>
#include <rcamera.h>
#include <rlgl.h>
#include <vector>

// Function that draws all planets
void DrawPlanet(Mesh mesh, Material material,
    float radius,
    float pivotSpeed,
    float orbitSpeed,
    Vector3 orbitOffset,
    Color color,
    float time)

{
    Matrix scale = MatrixScale(radius, radius, radius);


    Matrix pivotRotation = MatrixRotateY(time * pivotSpeed);

    Matrix translation = MatrixTranslate(
        orbitOffset.x,
        orbitOffset.y,
        orbitOffset.z
    );

    Matrix orbitRotation = MatrixRotateY(time * orbitSpeed);

 
    Matrix matrix = MatrixMultiply(
        orbitRotation,
        MatrixMultiply(
            translation,
            MatrixMultiply(pivotRotation, scale)
        )
    );

    material.maps[MATERIAL_MAP_DIFFUSE].color = color;

    DrawMesh(mesh, material, matrix);
}

int main()
{
    // Variables for the planet radius
    const float sunRad = 5.0f;
    const float mercuryRad = 0.5f;
    const float venusRad = 1.0f;
    const float earthRad = 2.0f;
    const float marsRad = 1.5f;
    const float jupiterRad = 4.0f;
    const float saturnRad = 3.0f;
    const float uranusRad = 3.5f;
    const float neptuneRad = 5.0f;

    InitWindow(768, 768, "Math");

    Camera camera;

    camera.position = { 75.0f, 60.0f, 45.0f };

    camera.target = Vector3Zeros;

    camera.up = Vector3UnitY;

    camera.fovy = 90.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    Mesh mesh = GenMeshSphere(1.0f, 16, 16);

    Material material = LoadMaterialDefault();

    DisableCursor();

    while (!WindowShouldClose())
    {
        float time = (float)GetTime();

        UpdateCamera(&camera, CAMERA_FREE);

        BeginDrawing();

        ClearBackground(WHITE);

        BeginMode3D(camera);

        DrawGrid(10, 10);

        DrawLine3D(Vector3Zeros, Vector3UnitX * 10.0f, RED);
        DrawLine3D(Vector3Zeros, Vector3UnitY * 10.0f, GREEN);
        DrawLine3D(Vector3Zeros, Vector3UnitZ * 10.0f, BLUE);

        // Sun
        DrawPlanet(mesh, material, sunRad,
            1.0f / 48.0f, 0.0f,
            { 0.0f, 0.0f, 0.0f },
            ORANGE, time);

        // Mercury
        DrawPlanet(mesh, material, mercuryRad,
            1.0f / 117.0f, 1.0f / 0.5f,
            { 10.0f, 0.0f, 0.0f },
            RED, time);

        // Venus
        DrawPlanet(mesh, material, venusRad,
            1.0f / 486.0f, 1.0f / 0.8f,
            { 20.0f, 0.0f, 0.0f },
            YELLOW, time);

        // Earth
        DrawPlanet(mesh, material, earthRad,
            1.0f / 2.0f, 1.0f,
            { 30.0f, 0.0f, 0.0f },
            GREEN, time);

        // Mars
        DrawPlanet(mesh, material, marsRad,
            1.0f / 2.2f, 1.0f / 2.0f,
            { 40.0f, 0.0f, 0.0f },
            MAROON, time);

        // Jupiter
        DrawPlanet(mesh, material, jupiterRad,
            1.0f / 0.8f, 1.0f / 11.0f,
            { 50.0f, 0.0f, 0.0f },
            BROWN, time);

        // Saturn
        DrawPlanet(mesh, material, saturnRad,
            1.0f, 1.0f / 29.0f,
            { 60.0f, 0.0f, 0.0f },
            GOLD, time);

        // Uranus
        DrawPlanet(mesh, material, uranusRad,
            1.0f / 1.6f, 1.0f / 84.0f,
            { 70.0f, 0.0f, 0.0f },
            PURPLE, time);

        // Neptune
        DrawPlanet(mesh, material, neptuneRad,
            1.0f / 48.0f, 1.0f / 164.0f,
            { 80.0f, 0.0f, 0.0f },
            BLUE, time);

        EndMode3D();

        EndDrawing();
    }
    UnloadMesh(mesh);
    UnloadMaterial(material);

    CloseWindow();

    return 0;
}