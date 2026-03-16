#include <iostream>
#include <sstream>
#include <string>

struct Object3D {
    float x, y, z;
    float vy;
};

void move_object(Object3D &obj, float dx, float dz) {
    obj.x += dx;
    obj.z += dz;
}

void apply_gravity(Object3D &obj, float gravity, float dt) {
    obj.vy += gravity * dt;
    obj.y += obj.vy * dt;

    if (obj.y < 0.0f) {
        obj.y = 0.0f;
        obj.vy = 0.0f;
    }
}

void run_simulation() {
    Object3D obj = {0.0f, 0.0f, 0.0f, 0.0f};

    float gravity = -9.8f;
    float dt = 0.1f;

    std::string line;

    while (true) {
        std::cout << "\nCurrent position: ("
                  << obj.x << ", "
                  << obj.y << ", "
                  << obj.z << ")";
        std::cout << " | Vertical velocity: " << obj.vy << "\n";

        std::cout << "Enter dx dz jump (press Enter to finish): ";

        std::getline(std::cin, line);

        if (line.empty()) {
            break;
        }

        std::stringstream ss(line);

        float dx, dz, jump;

        if (!(ss >> dx >> dz >> jump)) {
            std::cout << "Invalid input. Use: dx dz jump\n";
            continue;
        }

        move_object(obj, dx, dz);

        if (jump > 0.0f && obj.y == 0.0f) {
            obj.vy = jump;
        }

        apply_gravity(obj, gravity, dt);
    }

    std::cout << "\nFinal position: ("
              << obj.x << ", "
              << obj.y << ", "
              << obj.z << ")\n";
}