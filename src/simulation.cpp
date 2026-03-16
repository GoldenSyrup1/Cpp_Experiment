#include <iostream>

struct Object {
    float position;
    float velocity;
};

void update_object(Object &obj, float gravity, float dt) {
    obj.velocity += gravity * dt;
    obj.position += obj.velocity * dt;

    if (obj.position < 0.0f) {
        obj.position = 0.0f;
        obj.velocity = 0.0f;
    }
}

void run_simulation() {
    float gravity = -9.8f;
    float dt = 0.1f;

    Object objects[3] = {
        {10.0f, 0.0f},
        {20.0f, -2.0f},
        {15.0f, 5.0f}
    };

    for (int step = 0; step < 50; step++) {
        std::cout << "Step " << step << "\n";

        for (int i = 0; i < 3; i++) {
            update_object(objects[i], gravity, dt);

            std::cout << "  Object " << i + 1
                      << " -> Position: " << objects[i].position
                      << ", Velocity: " << objects[i].velocity
                      << "\n";
        }

        std::cout << "\n";
    }
}