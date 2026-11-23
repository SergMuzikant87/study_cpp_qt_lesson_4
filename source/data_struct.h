#pragma once

#include <cstdint>

typedef struct
{
    uint8_t mode;
    uint8_t cons;
    uint8_t errors;
    uint8_t pos_set;
    uint8_t pos_act;
    uint8_t temperature;
}Data;
