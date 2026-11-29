#pragma once

#include <cstdint>

typedef struct
{
    union
    {
        struct
        {
            uint8_t mode : 1;
            uint8_t motor_move_counter_clockwise : 1;
            uint8_t motor_move_clockwise : 1;
        };
        uint8_t status;
    };
    uint8_t cons;
    uint8_t errors;
    uint8_t pos_set;
    uint8_t pos_act;
    uint8_t temperature;
}Data;
