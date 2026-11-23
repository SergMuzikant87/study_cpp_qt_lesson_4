////////////////////////////////////////////////////////////////////////////////
/*
    Визуальный компонент
    разработал Николаев Сергей
*/
///////////////////////////////////////////////////////////////////////////////

#include "visual_component_rotation.h"

Status_Rotation::Status_Rotation(QWidget * parent, QString tittle, QTimer * update_timer)
: Status_Lamp(parent, tittle, update_timer, 0x04, false)
{
    __direction = ROTATION_DIRECTION_CLOCKWISE;
}

void Status_Rotation::value_set(bool value, rotation_direction_t direction)
{
    __direction = direction;
    Status_Lamp::value_set(value);
}

void Status_Rotation::paintEvent(QPaintEvent * event)
{
    Status_Lamp::paintEvent(event);
    QPainter painter(this);
    painter.translate(Status_Lamp::lamp_offset_left + (Status_Lamp::lamp_diametr >> 1), Status_Lamp::lamp_offset_top + (Status_Lamp::lamp_diametr >> 1));

    static const unsigned int center_circle_diametr = 14;
    static const int center_circle_radius = ((int)(center_circle_diametr >> 1));
    static const int center_circle_x = 0 - center_circle_radius;
    static const int center_circle_y = center_circle_x;

    static const unsigned int circle_2_diametr = Status_Lamp::lamp_diametr - 10;
    static const int circle_2_radius = (circle_2_diametr >> 1);
    static const int circle_2_x = 0 - circle_2_radius;
    static const int circle_2_y = circle_2_x;

    static const int line_x1 = 0;
    static const int line_y1 = (int)(Status_Lamp::lamp_diametr >> 1) - center_circle_radius;
    static const int line_x2 = 0;
    static int line_y2 = 0;
    int lines_count = 5;

    uint8_t rotation_step
    =
    (__direction == ROTATION_DIRECTION_CLOCKWISE ) ? 0x10 : ((~0x10) + 0x01);

    if(__lamp_enable)
    {
        __rotation += rotation_step;
    }

    uint32_t rotation_degree
    =
    (((((uint32_t)__rotation) * ((uint32_t)360)) + ((uint32_t)128)) >> 8);
    painter.rotate(rotation_degree);

    painter.setPen(QPen(Qt::black, 3));
    painter.setBrush(QBrush(QColor("#151515")));
    painter.drawEllipse(center_circle_x, center_circle_y, center_circle_diametr, center_circle_diametr);
    painter.setBrush(QBrush(Qt::transparent));
    painter.drawEllipse(circle_2_x, circle_2_y, circle_2_diametr, circle_2_diametr);

    static const int line_degree_offset = 360 / lines_count;
    while(lines_count--)
    {
        painter.drawLine(line_x1, line_y1, line_x2, line_y2);
        painter.rotate(line_degree_offset);
    }
}

void Status_Rotation::resizeEvent(QResizeEvent * event)
{
    Status_Lamp::resizeEvent(event);
}

