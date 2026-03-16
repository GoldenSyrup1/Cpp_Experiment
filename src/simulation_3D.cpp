#include <iostream>
#include <sstream>
#include <string>

struct Object3D {
    float x, y, z;
};

void move_object(Object3D &obj, float dx, float dy, float dz) {
    obj.x += dx;
    obj.y += dy;
    obj.z += dz;
}

void run_simulation() {

    Object3D obj = {0.0f, 0.0f, 0.0f};

    std::string line;

    while (true) {

        std::cout << "\nCurrent position: ("
                  << obj.x << ", "
                  << obj.y << ", "
                  << obj.z << ")\n";

        std::cout << "Enter movement (dx dy dz) or press Enter to finish: ";

        std::getline(std::cin, line);

        if (line.empty()) {
            break;
        }

        std::stringstream ss(line);

        float dx, dy, dz;

        if (!(ss >> dx >> dy >> dz)) {
            std::cout << "Invalid input. Try again.\n";
            continue;
        }

        move_object(obj, dx, dy, dz);
    }

    std::cout << "\nFinal position: ("
              << obj.x << ", "
              << obj.y << ", "
              << obj.z << ")\n";
}