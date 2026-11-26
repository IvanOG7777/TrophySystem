//
// Created by elder on 11/10/2026.
//

#include <iostream>

#include "../Header/tank.h"
#include "../Header/missile.h"
#include "../Header/gl_utils.h"

int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to init glfw" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    GameState state;
    Tank tank;
    Missile missile;
    float duration = 0.016f;

    tank.set_position(800,400);

    missile.set_position(200, 200);
    auto target_position = tank.get_position();
    missile.set_target(target_position);
    missile.target_radius = tank.get_tank_radius();

    state.missile = &missile;
    state.tank = &tank;

    missile.set_mass(2.0f);
    missile.set_velocity(8.0f, 4.0f);

    std::cout << "Before Integration" << std::endl;
    std::cout << "Mass: " << missile.mass << std::endl;
    std::cout << "Position: " << missile.position.x << ", " << missile.position.y << std::endl;
    std::cout << "Velocity: " << missile.velocity.x << ", " << missile.velocity.y << std::endl;
    std::cout << "Acceleration: " << missile.acceleration.x << ", " << missile.acceleration.y << std::endl;
    std::cout << "Time to target: " << missile.time_to_target << std::endl;
    std::cout << "Status: " << missile.status << std::endl;
    std::cout << "Collision type: " << missile.collision_type << std::endl;
    std:: cout << std:: endl;

    GLFWwindow *window = create_window(800, 800, "Trophy System");

    glfwSetWindowUserPointer(window, &state);

    glfwMakeContextCurrent(window);
    glfwSetKeyCallback(window, key_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        auto target = tank.get_position();
        // currently seems to be working on within the window
        if (missile.status == FLYING) {
            std::cout << "Target position: " << target.x << ", " << target.y << std::endl;
            missile.set_target(target);

            missile.update_projectile(duration);

            std::cout << "Mass: " << missile.mass << std::endl;
            std::cout << "Position: " << missile.position.x << ", " << missile.position.y << std::endl;
            std::cout << "Velocity: " << missile.velocity.x << ", " << missile.velocity.y << std::endl;
            std::cout << "Acceleration: " << missile.acceleration.x << ", " << missile.acceleration.y << std::endl;
            std::cout << "Time to target: " << missile.time_to_target << std::endl;
            std::cout << "Status: " << missile.status << std::endl;
            std::cout << "Collision type: " << missile.collision_type << std::endl;
            std::cout << std::endl;
        }


        glClear(GL_COLOR_BUFFER_BIT);


        glfwSwapBuffers(window);
    }

    std:: cout << "Tank position: " << tank.get_position().x << ", " << tank.get_position().y << std:: endl;

    glfwTerminate();
    return 0;
}
