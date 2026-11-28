//
// Created by elder on 11/10/2026.
//

#include <iostream>
#include <cassert>
#include "../Header/tank.h"

Tank::Tank() {
    health = 100.0f;
    tank_radius = 6.0f;
    length = 6.0f;
    width = 4.0f;
    heading_angle = 0.0f;
    current_speed = 0.0f;
    max_speed_forward = 50.0f; // Max n units forwards
    max_speed_reverse = 25.0f; // Max n units backwards
    acceleration_rate = 5.0f; //
    braking_rate = 50.0f;
    angular_velocity = 0.0f;
    state = OPERATIONAL;

    position = {};
    velocity = {};
    acceleration = {};
}

void Tank::integrate(float duration) {
    assert(duration > 0.0f);

    auto vel_new = velocity + acceleration * duration;
    auto vel_mag = get_magnitude(vel_new);

    if (vel_mag > max_speed_forward) {
        vel_new = (vel_new / vel_mag) * max_speed_forward;
    }
    const auto pos_new = position + vel_new * duration;

    velocity = vel_new;
    position = pos_new;
    current_speed = vel_mag;

    std:: cout << "Acceleration: " << acceleration.x << ", " << acceleration.y << std::endl;
    std:: cout << "Velocity: " << velocity.x << ", " << velocity.y << std::endl;
    std:: cout << "Position: " << position.x << ", " << position.y << std::endl;
    std:: cout << "Speed: " << current_speed << std:: endl;
    std:: cout << std:: endl;
}


void Tank::set_position(const float passed_x, const float passed_y) {
    position.x = passed_x;
    position.y = passed_y;
}
void Tank::set_position(const vec2 &passed_position) {
    position = passed_position;
}
vec2 Tank::get_position() {
    return position;
}

void Tank::set_acceleration(vec2 &direction) {
    acceleration = direction * acceleration_rate;
}

void Tank::set_braking_acceleration() {
    float mag = get_magnitude(velocity);
    if (mag > 0.0f) {
        auto normal = velocity / mag;

        auto brake_acceleration = normal * -braking_rate;

        acceleration = brake_acceleration;
    }
}


void Tank::set_health(float health_value) {
    health = health_value;
}

float Tank::get_health() {
    return health;
}


void Tank::set_tank_radius(float radius) {
    tank_radius = radius;
}
float Tank::get_tank_radius() {
    return tank_radius;
}
