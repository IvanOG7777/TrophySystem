//
// Created by elder on 11/10/2026.
//

#include <cassert>
#include "../Header/tank.h"

Tank::Tank() {
    health = 100.0f;
    position = {0,0};
    tank_radius = 5.0f;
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
