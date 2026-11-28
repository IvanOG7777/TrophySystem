//
// Created by elder on 11/10/2026.
//

#include <iostream>
#include <chrono>
#include <cmath>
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

    float duration = 1.0f / 60.0f;
    std:: vector<float> unit_circle = make_unit_circle(32);

    tank.set_position(400, 400);

    missile.set_position(200, 200);
    auto target_position = tank.get_position();
    missile.set_target(target_position);
    missile.set_target_radius(tank.get_tank_radius());

    state.missile = &missile;
    state.tank = &tank;

    missile.set_mass(2.0f);
    missile.set_velocity(8.0f, 4.0f);

    GLuint VBO, VAO, vertex_shader, fragment_shader, program;
    GLint uPos_location, uRadius_location, uWorldSize_location, uColor_location;


    GLFWwindow *window = create_window(800, 800, "Trophy System");

    glfwSetWindowUserPointer(window, &state);

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress)) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    // gen VAO and VBO
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    // Bind them
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // allocate enough space for gpu                Vectors total size int bytes  Pointer to first element in vector
    glBufferData(GL_ARRAY_BUFFER, unit_circle.size() * sizeof(float), unit_circle.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 2, (void*)0); // no offset, stride of 2 floats

    glEnableVertexAttribArray(0);

    // create and load shaders
    const char *vs = make_vertex_shader();
    const char *fs = make_fragment_shader();

    vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader, 1, &vs, nullptr);
    glCompileShader(vertex_shader);

    fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &fs, nullptr);
    glCompileShader(fragment_shader);

    // create program and load shaders to program
    program = glCreateProgram();
    glAttachShader(program, vertex_shader);
    glAttachShader(program, fragment_shader);
    glLinkProgram(program);

    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    // get location from shader, we pass variables from the main game loop
    uPos_location = glGetUniformLocation(program, "uPosition");
    uRadius_location = glGetUniformLocation(program, "uRadius");
    uWorldSize_location = glGetUniformLocation(program, "uWorldSize");
    uColor_location = glGetUniformLocation(program, "uColor");

    glUseProgram(program);

    // give shader real world sizes to turn to NDC
    glUniform2f(uWorldSize_location, 800.0f, 800.0f);

    // clear to black
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    GLsizei vertex_count = static_cast<GLsizei>(unit_circle.size() / 2);

    auto start_time = std::chrono::steady_clock::now();
    float accumulator = 0.0f;
    while (!glfwWindowShouldClose(window)) {

        auto current_time = std::chrono::steady_clock::now();
        std::chrono::duration<float> frame_time = current_time - start_time;
        start_time = current_time;

        accumulator += frame_time.count();

        glfwPollEvents();

        // change direction to acceleration for tank integration
        vec2 direction = {0,0};
        // Keyboard polling
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            direction.y += 1.0f;
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            direction.x -= 1.0f;
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            direction.y -= 1.0f;
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            direction.x += 1.0f;
        }

        float mag = std::sqrtf(direction.x * direction.x + direction.y * direction.y);
        if (mag > 0.0f) {
            direction = direction / mag;
        }

        // fixed time step
        while (accumulator >= duration) {
            // use ctrl for braking else just do normal acceleration
            if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS) {
                tank.set_braking_acceleration();
            } else {
                tank.set_acceleration(direction);
            }
            tank.integrate(duration);
            missile.update_projectile(duration, tank);
            accumulator -= duration;
        }

        auto tank_position = tank.get_position();
        auto missile_position = missile.get_position();
        missile.set_target(tank_position);

        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(program);

        glBindVertexArray(VAO);

        // set positions for tank dot
        glUniform2f(uPos_location, tank_position.x, tank_position.y);
        glUniform1f(uRadius_location, tank.get_tank_radius());
        glUniform3f(uColor_location, 0.0f, 1.0f, 0.0f);

        // draw tank dot
        glDrawArrays(GL_TRIANGLE_FAN, 0, vertex_count);

        //draw positions for missile got
        glUniform2f(uPos_location, missile_position.x, missile_position.y);
        glUniform1f(uRadius_location, missile.get_missile_radius());
        glUniform3f(uColor_location, 1.0f, 0.0f, 0.0f);

        // draw missile dot
        glDrawArrays(GL_TRIANGLE_FAN, 0, vertex_count);


        glfwSwapBuffers(window);
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(program);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
