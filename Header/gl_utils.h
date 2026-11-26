//
// Created by elder on 11/10/2026.
//

#ifndef TROPHYSYSTEM_GL_UTILS_H
#define TROPHYSYSTEM_GL_UTILS_H
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>

#include "../Header/missile.h"
#include "../Header/tank.h"

struct GameState {
    Missile *missile = nullptr;;
    Tank *tank = nullptr;
};
GLFWwindow *create_window (int w, int h, const char *title);

void key_callback(GLFWwindow *window, int key, int scancode, int action, int mods);

const char *make_vertex_shader();
const char *make_fragment_shader();

std::vector<float> make_unit_circle(int segments);

#endif //TROPHYSYSTEM_GL_UTILS_H