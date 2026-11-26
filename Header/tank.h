//
// Created by elder on 11/10/2026.
//

#ifndef TROPHYSYSTEM_TANK_H
#define TROPHYSYSTEM_TANK_H

#include  "../Header/vec2.h"

class Tank {
private:
    bool is_hit;
    float health;
    float tank_radius;
    vec2 position;

public:

    Tank();

    void set_position(float passed_x, float passed_y);
    void set_position(const vec2 &passed_position);
    vec2 get_position();

    void set_tank_radius(float radius);
    float get_tank_radius();
};

#endif //TROPHYSYSTEM_TANK_H