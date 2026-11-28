//
// Created by elder on 11/10/2026.
//

#include "../Header/gl_utils.h"
#include <iostream>
#include <cmath>


GLFWwindow *create_window(const int w, const int h, const char *title) {
    if (w == 0 || h == 0) {
        std:: cerr << "Width or Height is 0 , cant create window" << std:: endl;
    }

    GLFWwindow *window = glfwCreateWindow(w, h, title, nullptr, nullptr);

    if (window == nullptr) {
        glfwTerminate();
        std::cerr << "Failed to create window" << std::endl;
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    return window;
}

void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods) {
    GameState *state_pointer = static_cast<GameState*> (glfwGetWindowUserPointer(window));

    if (state_pointer == nullptr) {
        std:: cerr << "Game state pointer is null" << std:: endl;
        exit(EXIT_FAILURE);
    }

    if (state_pointer->tank == nullptr) {
        std:: cerr << "Tank pointer is null" << std:: endl;
        exit(EXIT_FAILURE);
    }

    auto position = state_pointer->tank->get_position();
    if (key == GLFW_KEY_W && (action == GLFW_REPEAT || action == GLFW_PRESS)) {
        position.y += 1.5;
        state_pointer->tank->set_position(position);
    }

    if (key == GLFW_KEY_S && (action == GLFW_REPEAT || action == GLFW_PRESS)) {
        position.y -= 1.5;
        state_pointer->tank->set_position(position);
    }

    if (key == GLFW_KEY_A && (action == GLFW_REPEAT || action == GLFW_PRESS)) {
        position.x -= 1.5;
        state_pointer->tank->set_position(position);
    }

    if (key == GLFW_KEY_D && (action == GLFW_REPEAT || action == GLFW_PRESS)) {
        position.x += 1.5;
        state_pointer->tank->set_position(position);
    }
}

const char *make_vertex_shader() {
    return R"GLSL(
        #version 330 core
        layout(location = 0) in vec2 aPos; // local vertex position

        // All uniform values are passed from main
        uniform vec2 uPosition; // center of circle missile/tank pos.x/pos.y
        uniform float uRadius; // radius of object
        uniform vec2 uWorldSize; // dimensions of your coordinate system

        void main() {
            vec2 world_pos = aPos * uRadius + uPosition;

            vec2 NDC = (world_pos / uWorldSize) * 2.0 - 1.0;
            gl_Position = vec4(NDC, 0.0, 1.0);
        }
    )GLSL";
}

const char *make_fragment_shader() {
    return R"GLSL(
        #version 330 core

        uniform vec3 uColor; // passed color from main color of object
        out vec4 frag_color;

        void main() {
            frag_color = vec4(uColor, 1.0);
        }
    )GLSL";
}

std:: vector<float> make_unit_circle(int segments) {
    std:: vector<float> unit_circle;

    unit_circle.reserve((segments + 2) * 2);

    // center of circle
    unit_circle.push_back(0.0f);
    unit_circle.push_back(0.0f);

    for (int i = 0; i <= segments; i++) {
        float angle = static_cast<float>((2.0f * 3.14159 * static_cast<float>(i))) / static_cast<float>(segments);

        float x = std::cosf(angle);
        float y = std:: sinf(angle);

        unit_circle.push_back(x);
        unit_circle.push_back(y);
    }

    return unit_circle;
}