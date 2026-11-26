//
// Created by elder on 11/10/2026.
//

#include "../Header/gl_utils.h"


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
        position.y++;
        state_pointer->tank->set_position(position);
    }

    if (key == GLFW_KEY_S && (action == GLFW_REPEAT || action == GLFW_PRESS)) {
        position.y--;
        state_pointer->tank->set_position(position);
    }

    if (key == GLFW_KEY_A && (action == GLFW_REPEAT || action == GLFW_PRESS)) {
        position.x--;
        state_pointer->tank->set_position(position);
    }

    if (key == GLFW_KEY_D && (action == GLFW_REPEAT || action == GLFW_PRESS)) {
        position.x++;
        state_pointer->tank->set_position(position);
    }
}
