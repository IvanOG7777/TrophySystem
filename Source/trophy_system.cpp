//
// Created by elder on 11/10/2026.
//

#include "../Header/trophy_system.h"

TrophySystem::TrophySystem() {
    counter_mesures_count = 4;;
    tracking_radius = 10;
    kill_radius = 6;
    missile_detected = false;
    tracking = false;
    position = {0,0};
    missile_position = {0,0};
}
