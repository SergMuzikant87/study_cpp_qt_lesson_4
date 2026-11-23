#pragma once

#include <cstdint>

int16_t scale_int16(int16_t x, int16_t x1, int16_t x2, int16_t y1, int16_t y2);

class PID_Regulyator
{
    float act_prev;
    float part_P;
    float part_I;
    float part_D;
    uint16_t counter;
    const float out_minimum;
    const float out_maximum;

public:
    PID_Regulyator(float out_minimum = 0.0, float out_maximum = 100.0);
    int16_t update(float set, float act, float koef_P = 2.0, float koef_I = 0.5, float koef_D = 3.0, uint16_t period = 10);
};
