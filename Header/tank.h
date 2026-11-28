//
// Created by elder on 11/10/2026.
//

#ifndef TROPHYSYSTEM_TANK_H
#define TROPHYSYSTEM_TANK_H

#include  "../Header/vec2.h"

enum State {
    OPERATIONAL,
    DAMAGED,
    CRITICAL,
};

class Tank {
private:
    float health;
    float tank_radius;
    float length;
    float width;
    float heading_angle;
    float current_speed;
    float max_speed_forward;
    float max_speed_reverse;
    float acceleration_rate;
    float braking_rate;
    float angular_velocity;
    State state;

    vec2 position;
    vec2 velocity;
    vec2 acceleration;


public:

    Tank();

    void integrate(float duration);

    void set_position(float passed_x, float passed_y);
    void set_position(const vec2 &passed_position);
    vec2 get_position();

    void set_acceleration(vec2 &acc);
    void set_braking_acceleration();

    void set_health(float health_value);
    float get_health();

    void set_tank_radius(float radius);
    float get_tank_radius();
};

#endif //TROPHYSYSTEM_TANK_H