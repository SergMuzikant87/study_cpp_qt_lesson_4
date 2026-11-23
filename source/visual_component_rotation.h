////////////////////////////////////////////////////////////////////////////////
/*
    Визуальный компонент
    разработал Николаев Сергей
*/
///////////////////////////////////////////////////////////////////////////////
///
#pragma once

#include "visual_components_lamps.h"

typedef enum
{
    ROTATION_DIRECTION_CLOCKWISE,
    ROTATION_DIRECTION_COUNTER_CLOCKWISE
}rotation_direction_t;

class Status_Rotation : public Status_Lamp
{
    Q_OBJECT

    QPixmap __cache;
    rotation_direction_t __direction;
    uint8_t __rotation;

public:
    explicit Status_Rotation(QWidget * parent = nullptr, QString tittle = "Двигатель", QTimer * update_timer = nullptr);
    void value_set(bool value, rotation_direction_t direction);

protected:
    // Событие перерисовки визуального компонента
    void paintEvent(QPaintEvent * event) override;
    // Событие изменения размера визуального компонента
    void resizeEvent(QResizeEvent * event) override;
};
