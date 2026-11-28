//
// Created by elder on 11/10/2026.
//

#ifndef TROPHYSYSTEM_TROPHY_SYSTEM_H
#define TROPHYSYSTEM_TROPHY_SYSTEM_H
#include "vec2.h"

enum Status {
    IDLE,
    TRACKING,
};

class TrophySystem {
private:
    int counter_mesures_count;
    float tracking_radius;
    float kill_radius;
    bool missile_detected;
    bool tracking;
    vec2 position;
    vec2 missile_position;

public:

    TrophySystem();
};

#endif //TROPHYSYSTEM_TROPHY_SYSTEM_H