#include "functions.h"

int16_t scale_int16(int16_t x, int16_t x1, int16_t x2, int16_t y1, int16_t y2)
{
    return (((x - x1) * (y2 - y1)) / (x2 -x1)) + y1;
}


PID_Regulyator::PID_Regulyator(float out_minimum, float out_maximum)
    : out_minimum(out_minimum), out_maximum(out_maximum)
{
    act_prev = 0.0;
    part_P = 0.0;
    part_I = 0.0;
    part_D = 0.0;
    counter = 0;
}

int16_t PID_Regulyator::update(float set, float act, float koef_P, float koef_I, float koef_D, uint16_t period)
{
    float err = (set - act);
    part_P = koef_P * err;
    if(counter >= period)
    {
        counter = 0;
        part_I += (koef_I * err);
        if(part_I > (out_maximum - out_minimum))
        {
            part_I = (out_maximum - out_minimum);
        }
        if(part_I < (out_minimum - out_maximum))
        {
            part_I = (out_minimum - out_maximum);
        }
        part_D = (koef_D * (act_prev - act));
        act_prev = act;
    }
    counter++;
    float out = (part_P + part_I + part_D);
    if(out > out_maximum)
    {
        out = out_maximum;
    }
    else if(out < out_minimum)
    {
        out = out_minimum;
    }
    return static_cast<int16_t>(out);
}
