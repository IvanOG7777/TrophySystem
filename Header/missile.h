//
// Created by elder on 11/10/2026.
//

#ifndef TROPHYSYSTEM_PROJECTILE_H
#define TROPHYSYSTEM_PROJECTILE_H

#include  "../Header/vec2.h"
#include "../Header/tank.h"

enum Status {
    IDLE,
    FLYING,
    IMPACTED,
    EXPIRED,
};

enum Collision_Type {
    NONE,
    GROUND,
    TARGET
};

class Missile {
private:
    float damage;
    float time_to_target;
    float mass;
    float missile_radius;
    float target_radius;
    Status status;
    Collision_Type collision_type;
    vec2 target_location;
    vec2 position;
    vec2 velocity;
    vec2 acceleration;

public:
    Missile();

    void integrate(float duration);
    void follow_target();
    void check_collision(Tank &targeted_tank);
    void update_projectile(float duration, Tank &targeted_tank);
    vec2 quadratic_drag_force(vec2 &relative_force);

    vec2 get_directional_vector(const vec2 &target, const vec2 &current_pos);
    float get_magnitude(const vec2 &vector);
    vec2 get_normal(const vec2 &target, const vec2 &current_pos);
    void set_damage(float passed_damage);

    void set_position(float passed_x, float passed_y);
    void set_position(const vec2 &passed_position);
    vec2 get_position();

    void set_velocity(float passed_x, float passed_y);
    void set_velocity(const vec2 &passed_velocity);
    vec2 get_velocity();

    void set_acceleration(float passed_x, float passed_y);
    void set_acceleration(const vec2 &passed_acceleration);
    vec2 get_acceleration();

    void set_target(vec2 &passed_target);
    void set_target_radius(float radius);
    vec2 get_target();

    float get_missile_radius();

    float get_time_to_target();

    Status get_status();

    void set_mass(float passed_mass);

};

#endif //TROPHYSYSTEM_PROJECTILE_H