//////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    Визуальный компонент "Стрелочный индикатор".
    разработал Николаев Сергей
*/
///////////////////////////////////////////////////////////////////////////////////////////////////////////

#include "visual_component_indicator.h"
#include <qt6/QtGui/QResizeEvent>
#include <qt6/QtCore/qrect.h>
#include <qt6/QtCore/QPoint>
#include <qt6/QtCore/QDebug>
#include <qt6/QtGui/QFont>

/*
        Конструктор
        Параметры:
            QWidget * parent
            QTimer * update_timer - указатель на счётчик по сигналу timeout() которого
                                    будет происходить перерисовка поворота стрелки и
                                    перерисовка цвета фона
            QString tittle - заголовок, который будет отображаться в центре индикатора
            int8_t treshold_underrange - порог значения отображаемой величины, ниже которого
                                    значение считается некорректным. Так же этот порог
                                    является точкой масштабирования отображаемой величины,
                                    и соответветствует минимальному значению этой величины, и
                                    минимальному значению угла поворота стрелки. Если значение
                                    отображаемой величины ниже этого порога, угол поворота стрелки
                                    не будет ниже минимального угла поворота стрелки.
                                    Фон индикатора становится красным.
            int8_t treshold_very_small - порог отображаемого значения величины, при достижении
                                    и ниже которого считается, что текущее значение очень мало
                                    и соответствует ошибки. Фон индикатора мигает красным цветом.
            int8_t treshold_small - порог отображаемого значения величины, при достижении
                                    и ниже которого считается, что текущее значение мало
                                    и соответствует предупреждению.
                                    Фон индикатора становится желтым.
            int8_t treshold_large - порог отображаемого значения величины, при достижении
                                    и выше которого считается, что текущее значение велико
                                    и соответствует предупреждению.
                                    Фон индикатора становится желтым.
            int8_t treshold_very_large - порог отображаемого значения величины, при достижении
                                    и выше которого считается, что текущее значение очень велико
                                    и соответствует ошибке.
                                    Фон индикатора мигает красным цветом.
            int8_t treshold_overrange - порог значения отображаемой величины, выше которого
                                    значение считается некорректным. Так же этот порог
                                    является точкой масштабирования отображаемой величины,
                                    и соответветствует максимальному значению этой величины, и
                                    максимальному значению угла поворота стрелки. Если значение
                                    отображаемой величины выше этого порога, угол поворота стрелки
                                    не будет выше максимальнолго угла поворота стрелки.
            uint16_t height - высота индикатора. Значение по умолчанию 180. Изменять это значение
                                    не желательно.
            uint8_t scale_gradations_count - Количество основных градаций шкалы, которые с надписями
                                    значения отображаемой величины. Значение по умолчанию 5.
            uint8_t scale_sub_gradations_count - Количество дополнительных градаций шкалы без подписей.
                                    Эти градации могут совпадать с основными. Значение по умолчанию 30.
            int16_t tittle_offset_x Смещение по оси X заголовка индикатора. Значение по умолчанию 120.
*/
Indicator::Indicator(QWidget *parent, QTimer *update_timer, QString tittle, int8_t treshold_underrange,
int8_t treshold_very_small, int8_t treshold_small, int8_t treshold_large, int8_t treshold_very_large,
int8_t treshold_overrange, uint16_t height, uint8_t scale_gradations_count, uint8_t scale_sub_gradations_count,
int16_t tittle_offset_x)
: QWidget(parent)
{
    setParent(parent);

    // Установка размера визуального компонента
    setFixedHeight(height);
    setFixedWidth(height << 1);
    // Заголовок визуального компонента
    __tittle = tittle;
    // Смещение заголовка визуального компонента по оси X
    __tittle_offset_x = tittle_offset_x;
    // Количество градаций шкалы
    __scale_gradations_count = scale_gradations_count;
    __scale_sub_gradations_count = scale_sub_gradations_count;
    // Таймер, по сигналу timeout() которого будет происходить обновление угла поворота стрелки
    // и цвета фона визуального компонента
    __update_timer = update_timer;

    // Пороги значений отоброажаемой величины
    __tresholds[INDICATOR_TRESHOLD_UNDERRANGE] = treshold_underrange;
    __tresholds[INDICATOR_TRESHOLD_VERY_SMAL] = treshold_very_small;
    __tresholds[INDICATOR_TRESHOLD_SMAL] = treshold_small;
    __tresholds[INDICATOR_TRESHOLD_LARGE] = treshold_large;
    __tresholds[INDICATOR_TRESHOLD_VERY_LARGE] = treshold_very_large;
    __tresholds[INDICATOR_TRESHOLD_OVERRANGE] = treshold_overrange;

    // Цвета фона визуального компоненты
    __colors[INDICATOR_COLOR_OK] = Qt::lightGray;
    __colors[INDICATOR_COLOR_WARNING] = Qt::yellow;
    __colors[INDICATOR_COLOR_FAULT] = Qt::red;

    QObject::connect(this, &Indicator::signal_value_set, this, &Indicator::slot_value_set, Qt::QueuedConnection);
    QObject::connect(__update_timer, &QTimer::timeout, this, &Indicator::slot_update_timer_timeout, Qt::QueuedConnection);

    value_set(0);
}

// Установка значения отображаемой величины
void Indicator::value_set(int8_t value)
{
    uint8_t selected_color_index = INDICATOR_COLOR_OK;
    uint8_t blink_enable = INDICATOR_BLINK_DISABLE;

    // Получения угла поворота стрелки в градусах
    uint8_t degree
    =
    scale
    (
        value,
        __tresholds[INDICATOR_TRESHOLD_UNDERRANGE],
        __tresholds[INDICATOR_TRESHOLD_OVERRANGE],
        INDICATOR_DEGREE_MINIMUM,
        INDICATOR_DEGREE_MAXIMUM
    );

    // Угол поворота стрелки должен в определённых пределах
    degree =  (degree > INDICATOR_DEGREE_MAXIMUM) ? INDICATOR_DEGREE_MAXIMUM
             : (degree < INDICATOR_DEGREE_MINIMUM) ? INDICATOR_DEGREE_MINIMUM
                                                   : degree;

    // Определение цвета фона
    if(value <= __tresholds[INDICATOR_TRESHOLD_UNDERRANGE])
    {
        selected_color_index = INDICATOR_COLOR_FAULT;
    }
    else if((value > __tresholds[INDICATOR_TRESHOLD_UNDERRANGE]) && (value <= __tresholds[INDICATOR_TRESHOLD_VERY_SMAL]))
    {
        selected_color_index = INDICATOR_COLOR_FAULT;
        blink_enable = INDICATOR_BLINK_ENABLE;
    }
    else if((value > __tresholds[INDICATOR_TRESHOLD_VERY_SMAL]) && (value <= __tresholds[INDICATOR_TRESHOLD_SMAL]))
    {
        selected_color_index = INDICATOR_COLOR_WARNING;
    }
    else if((value > __tresholds[INDICATOR_TRESHOLD_SMAL]) && (value < __tresholds[INDICATOR_TRESHOLD_LARGE]))
    {
        selected_color_index = INDICATOR_COLOR_OK;
    }
    else if((value >= __tresholds[INDICATOR_TRESHOLD_LARGE]) && (value < __tresholds[INDICATOR_TRESHOLD_VERY_LARGE]))
    {
        selected_color_index = INDICATOR_COLOR_WARNING;
    }
    else if((value >= __tresholds[INDICATOR_TRESHOLD_VERY_LARGE]) && (value < __tresholds[INDICATOR_TRESHOLD_OVERRANGE]))
    {
        selected_color_index = INDICATOR_COLOR_FAULT;
        blink_enable = INDICATOR_BLINK_ENABLE;
    }
    else
    {
        selected_color_index = INDICATOR_COLOR_FAULT;
    }

    // Генерация сигнала на установку новых ЧИСЛОВЫХ (НЕ ПЕРЕРИСОВКА) значений
    // угла поворота стрелки, индекса текущего цвета фона в массиве цветов фона,
    // включения/выключения мигания цвета фона.
    emit signal_value_set(degree, selected_color_index, blink_enable);
}

// Масштабирование
int16_t Indicator::scale(int16_t x, int16_t x1, int16_t x2, int16_t y1, int16_t y2)
{
    return (((x - x1) * (y2 - y1)) / (x2 -x1)) + y1;
}

// Событие перерисовки визуального компонента
void Indicator::paintEvent(QPaintEvent * event)
{
    QPainter painter(this);
    paint_changed_backround(&painter);
    painter.drawPixmap(0,0,__static_part_pixmap);
    paint_changed_parts(&painter);
}

// Событие изменения размера визуального компонента
void Indicator::resizeEvent(QResizeEvent * event)
{
    __static_part_pixmap = QPixmap(event->size());
    __static_part_pixmap.fill(Qt::transparent);
    paint_static_parts();
    QWidget::resizeEvent(event);
}

// Рисование цвета фона визуального компонента.
// Цвет изменяется в зависимости от значения величины, которую отображает индикатор.
void Indicator::paint_changed_backround(QPainter * painter)
{
    painter->setPen(Qt::black);
    painter->setBrush(Qt::black);
    painter->fillRect(rect(), __colors[__selected_color_index & (__blink_enable | __blink_mask)]);
    __blink_mask ^= INDICATOR_BLINK_TOGGLE_MASK;
}

// Рисование неизменяемых частей визуального компонента.
// То есть рисование делений градаций индикатора, надписей.
// Рисуется 1 раз.
void Indicator::paint_static_parts(void)
{
    int half_width = (int)(((unsigned int)width()) >> 1);
    int half_height = (int)(((unsigned int)height()) >> 1);

    QPainter painter(&__static_part_pixmap);
    painter.setRenderHint(QPainter::Antialiasing);
    QPen pen;

    // Рисование заголовка
    int tittle_offset_y = half_height + (half_height >> 2);
    pen.setColor(Qt::black);
    pen.setWidth(5);
    painter.setPen(pen);
    painter.setFont(QFont("Times New Roman", 14, QFont::Bold));
    painter.drawText(__tittle_offset_x, tittle_offset_y, __tittle);

    // Рисование рамки
    pen.setColor(Qt::black);
    pen.setWidth(5);
    painter.setPen(pen);
    painter.drawRect(0, 0, width(), height());

    // Переход к основанию, относительно которого вращается стрелка
    // относительно этой точки и этого угла поворота будет происходить
    // дальнейшее рисование
    const int OFFSET_TRANSLATE_X = half_width;
    const int OFFSET_TRANSLATE_Y = height();
    const int OFFSET_ROTATE_DEGREE = -90;
    painter.translate(OFFSET_TRANSLATE_X, OFFSET_TRANSLATE_Y);
    painter.rotate(OFFSET_ROTATE_DEGREE);
    painter.save();

    //Рисование мелких делений шкалы, которых много
    const int scale_gradation_x1 = 0;
    const int scale_gradation_x2 = 0;
    int offset_y1 = 10;
    int scale_gradation_lenght = 7;
    int scale_gradation_y1 = (0 - half_width) + offset_y1;
    int scale_gradation_y2 = scale_gradation_y1 + scale_gradation_lenght;
    int scale_gradation_degree = scale(1, 0, __scale_sub_gradations_count, 0, INDICATOR_DEGREE_MAXIMUM - INDICATOR_DEGREE_MINIMUM);

    pen.setWidth(2);
    painter.setPen(pen);
    painter.rotate(INDICATOR_DEGREE_MINIMUM);
    for(int scale_gradation_index = 0; scale_gradation_index <= __scale_sub_gradations_count; scale_gradation_index++)
    {
        painter.drawLine(scale_gradation_x1, scale_gradation_y1, scale_gradation_x2, scale_gradation_y2);
        painter.rotate(scale_gradation_degree);
    }
    painter.restore();

    // Рисование крупных делений шкалы вместе с соответствующими им числовыми значениями величины
    painter.save();

    pen.setWidth(3);
    pen.setColor(Qt::black);
    painter.setPen(pen);

    scale_gradation_lenght = 15;
    scale_gradation_y2 = scale_gradation_y1 + scale_gradation_lenght;
    int scale_gradation_label_x = -10;
    int scale_gradation_label_y = scale_gradation_y2 + 15;
    scale_gradation_degree = scale(1, 0, __scale_gradations_count, 0, INDICATOR_DEGREE_MAXIMUM - INDICATOR_DEGREE_MINIMUM);
    painter.rotate(INDICATOR_DEGREE_MINIMUM);
    for(int scale_gradation_index = 0; scale_gradation_index <= __scale_gradations_count; scale_gradation_index++)
    {
        painter.drawLine(scale_gradation_x1, scale_gradation_y1, scale_gradation_x2, scale_gradation_y2);
        int scale_gradation_value = scale(scale_gradation_index, 0, __scale_gradations_count, __tresholds[INDICATOR_TRESHOLD_UNDERRANGE], __tresholds[INDICATOR_TRESHOLD_OVERRANGE]);
        QString scale_gradation_label_text = QString::number(scale_gradation_value);
        painter.drawText(scale_gradation_label_x, scale_gradation_label_y, scale_gradation_label_text);
        painter.rotate(scale_gradation_degree);
    }
    painter.restore();

    // Рисование основания относительно которого крутится стрелка
    painter.save();
    painter.setBrush(QColor("#181929"));
    painter.drawEllipse(QPoint(0,0), 12, 12);
    painter.restore();
}

// Перерисовка стрелки под нужным углом поворота.
// Угол поворота изменяется в зависимости от значения величины, которую отображает индикатор.
void Indicator::paint_changed_parts(QPainter * painter)
{
    int half_width = (int)(((unsigned int)width()) >> 1);

    // Настройка линии рисования
    QPen pen;
    pen.setWidth(3);
    pen.setColor(Qt::black);
    painter->setPen(pen);

    // Переход к точке относительно которой будет происходить рисование
    // Переход к основанию, относительно которого вращается стрелка
    // относительно этой точки и этого угла поворота будет происходить
    // дальнейшее рисование
    const int OFFSET_TRANSLATE_X = half_width;
    const int OFFSET_TRANSLATE_Y = height();
    const int OFFSET_ROTATE_DEGREE = -90;
    painter->translate(OFFSET_TRANSLATE_X, OFFSET_TRANSLATE_Y);
    painter->rotate(OFFSET_ROTATE_DEGREE);
    painter->save();

    // Перед тем, как рисовать стрелку, поворачиваем координаты на угол, соответствующий значению величины,
    // которую отображает индикатор
    painter->rotate(__degree);

    // Вычисление координат стрелки с учётом отступа.
    int y1_offset = 10;
    int y1 = 0 - half_width + y1_offset;

    // Рисование стрелки под углом, на который повернули координаты.
    // Этот угол соответствует значению отображаемой индикатором величины.
    //painter->drawLine(0, y1, 0, 0);
    QPolygon poligon;
    poligon << QPoint(0, y1) << QPoint(5, 0) << QPoint(-5, 0);
    pen.setColor("#181929");
    painter->setPen(pen);
    painter->drawPolygon(poligon);
    painter->restore();
}

// Реакция на сигнал signal_value_set(), который инициируется методом value_set()
void Indicator::slot_value_set(uint8_t degree, uint8_t selected_color_index, uint8_t blink_enable)
{
    __degree = degree;
    __selected_color_index = selected_color_index;
    __blink_enable = blink_enable;
}

// Реакция на сигнал timeout() таймера __update_timer
void Indicator::slot_update_timer_timeout(void)
{
    update();
}
