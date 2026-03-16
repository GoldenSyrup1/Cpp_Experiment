#include "raylib.h"
#include "math.h"
#include <cmath>

struct Object3D {
    float x, y, z;
    float vy;
};

void run_simulation() {
    InitWindow(GetMonitorWidth(0), GetMonitorHeight(0), "3D Simulation");
    ToggleFullscreen();
    SetTargetFPS(60);

    Object3D obj = { 0.0f, 0.0f, 0.0f, 0.0f };

    Camera3D camera = { 0 };
    camera.position = { 6.0f, 4.0f, 6.0f };
    camera.target = { obj.x, obj.y + 1.0f, obj.z };
    camera.up = { 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    int cameraMode = CAMERA_THIRD_PERSON;

    float gravity = -20.0f;
    float jumpStrength = 8.0f;
    float moveSpeed = 5.0f;

    float orbitalAngle = 0.0f;
    float orbitalDistance = 8.0f;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        if (IsKeyPressed(KEY_ONE)) cameraMode = CAMERA_FIRST_PERSON;
        if (IsKeyPressed(KEY_TWO)) cameraMode = CAMERA_THIRD_PERSON;
        if (IsKeyPressed(KEY_THREE)) cameraMode = CAMERA_ORBITAL;

        float wheel = GetMouseWheelMove();

        if (cameraMode == CAMERA_ORBITAL) {
            orbitalDistance -= wheel;
            if (orbitalDistance < 2.0f) orbitalDistance = 2.0f;
            if (orbitalDistance > 20.0f) orbitalDistance = 20.0f;

            if (IsKeyDown(KEY_Q)) orbitalAngle -= 1.5f * dt;
            if (IsKeyDown(KEY_E)) orbitalAngle += 1.5f * dt;

            camera.target = { obj.x, obj.y + 1.0f, obj.z };
            camera.position.x = camera.target.x + orbitalDistance * cosf(orbitalAngle);
            camera.position.y = camera.target.y + orbitalDistance * 0.5f;
            camera.position.z = camera.target.z + orbitalDistance * sinf(orbitalAngle);
        } else {
            UpdateCamera(&camera, cameraMode);
        }

        Vector3 forward = {
            camera.target.x - camera.position.x,
            0.0f,
            camera.target.z - camera.position.z
        };

        float forwardLength = sqrtf(forward.x * forward.x + forward.z * forward.z);
        if (forwardLength > 0.0f) {
            forward.x /= forwardLength;
            forward.z /= forwardLength;
        }

        Vector3 right = {
            -forward.z,
            0.0f,
            forward.x
        };

        if (IsKeyDown(KEY_W)) {
            obj.x += forward.x * moveSpeed * dt;
            obj.z += forward.z * moveSpeed * dt;
        }
        if (IsKeyDown(KEY_S)) {
            obj.x -= forward.x * moveSpeed * dt;
            obj.z -= forward.z * moveSpeed * dt;
        }
        if (IsKeyDown(KEY_D)) {
            obj.x += right.x * moveSpeed * dt;
            obj.z += right.z * moveSpeed * dt;
        }
        if (IsKeyDown(KEY_A)) {
            obj.x -= right.x * moveSpeed * dt;
            obj.z -= right.z * moveSpeed * dt;
        }

        if (IsKeyPressed(KEY_SPACE) && obj.y == 0.0f) {
            obj.vy = jumpStrength;
        }

        obj.vy += gravity * dt;
        obj.y += obj.vy * dt;

        if (obj.y < 0.0f) {
            obj.y = 0.0f;
            obj.vy = 0.0f;
        }

        if (cameraMode == CAMERA_FIRST_PERSON) {
            Vector3 viewDir = {
                camera.target.x - camera.position.x,
                0.0f,
                camera.target.z - camera.position.z
            };

            float viewLen = sqrtf(viewDir.x * viewDir.x + viewDir.z * viewDir.z);
            if (viewLen > 0.0f) {
                viewDir.x /= viewLen;
                viewDir.z /= viewLen;
            }

            camera.position = { obj.x, obj.y + 1.8f, obj.z };
            camera.target = {
                camera.position.x + viewDir.x,
                camera.position.y,
                camera.position.z + viewDir.z
            };
        } else if (cameraMode == CAMERA_THIRD_PERSON) {
            Vector3 camOffset = {
                camera.position.x - camera.target.x,
                camera.position.y - camera.target.y,
                camera.position.z - camera.target.z
            };

            camera.target = { obj.x, obj.y + 1.0f, obj.z };
            camera.position = {
                camera.target.x + camOffset.x,
                camera.target.y + camOffset.y,
                camera.target.z + camOffset.z
            };
        } else if (cameraMode == CAMERA_ORBITAL) {
            camera.target = { obj.x, obj.y + 1.0f, obj.z };
            camera.position.x = camera.target.x + orbitalDistance * cosf(orbitalAngle);
            camera.position.y = camera.target.y + orbitalDistance * 0.5f;
            camera.position.z = camera.target.z + orbitalDistance * sinf(orbitalAngle);
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(camera);

        DrawPlane({0.0f, 0.0f, 0.0f}, {40.0f, 40.0f}, LIGHTGRAY);
        DrawCube({obj.x, obj.y + 0.5f, obj.z}, 1.0f, 1.0f, 1.0f, BLUE);
        DrawCubeWires({obj.x, obj.y + 0.5f, obj.z}, 1.0f, 1.0f, 1.0f, DARKBLUE);
        DrawGrid(40, 1.0f);

        EndMode3D();

        DrawText("WASD move relative to camera", 20, 20, 20, BLACK);
        DrawText("SPACE jump", 20, 50, 20, BLACK);
        DrawText("1 first person | 2 third person | 3 orbital", 20, 80, 20, BLACK);
        DrawText("Q/E rotate orbital | Mouse wheel zoom", 20, 110, 20, BLACK);

        EndDrawing();
    }

    CloseWindow();
}