//////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
   Визуальный компонент "Стрелочный индикатор".
   разработал Николаев Сергей
*/
///////////////////////////////////////////////////////////////////////////////////////////////////////////

#pragma once

#include <cstdint>
#include <qt6/QtWidgets/QWidget>
#include <qt6/QtWidgets/QLabel>
#include <qt6/QtCore/QObject>
#include <qt6/QtCore/qstring.h>
#include <qt6/QtCore/QTimer>
#include <qt6/QtGui/QPainter>
#include <qt6/QtGui/QPixmap>
#include <qt6/QtGui/QColor>
#include <qt6/QtCore/QList>
#include <qt6/QtCore/QMap>
#include <qt6/QtCore/QPair>

/*
    Стрелочный индикатор.
*/

class Indicator : public QWidget
{
    Q_OBJECT

    // Минимальное значение угла поворота стрелки. Соответствует минимальному значению отображаемой величины.
    #define INDICATOR_DEGREE_MINIMUM (30)
    // Максимальное значение угла поворота стрелки. Соответствует максимальному значению отображаемой величины.
    #define INDICATOR_DEGREE_MAXIMUM (150)

    // Индексы порога в массиве порогов значений отображаемой величины.
    enum : uint8_t
    {
        INDICATOR_TRESHOLD_UNDERRANGE,
        INDICATOR_TRESHOLD_VERY_SMAL,
        INDICATOR_TRESHOLD_SMAL,
        INDICATOR_TRESHOLD_LARGE,
        INDICATOR_TRESHOLD_VERY_LARGE,
        INDICATOR_TRESHOLD_OVERRANGE,
        INDICATOR_TRESHOLDS_COUNT
    }indicator_tresholds_t;

    // Индексы цвета в массиве цветов. Каждый цвет соответствует достижению определённого порога отображаемой величиной.
    enum : uint8_t
    {
        INDICATOR_COLOR_OK = 0,
        INDICATOR_COLOR_WARNING,
        INDICATOR_COLOR_FAULT,
        INDICATOR_COLORS_COUNT
    }indicator_colors_t;

    // Включение мигания цветом фона
    enum : uint8_t
    {
        INDICATOR_BLINK_ENABLE = 0x00,  // Мигание включено
        INDICATOR_BLINK_DISABLE = 0xFF  // Мигание выключено
    }indicator_blink_t;

    // Маска мигания
    #define INDICATOR_BLINK_TOGGLE_MASK 0xFF

    QPixmap __static_part_pixmap;                   // Сюда сохраняется неизменяемая часть рисунка
    QTimer * __update_timer = nullptr;              // Таймер, по событию которого будет происходить перерисовка
    QString __tittle;                               // Заголовок визуального компонента
    QColor __colors[INDICATOR_COLORS_COUNT];        // Цвета фона
    int8_t __tresholds[INDICATOR_TRESHOLDS_COUNT];  // Пороги значений отображаемой индикатором величины, которые соответствуют цветам фона
    uint8_t __degree;                               // Градус поворота стрелки
    uint8_t __selected_color_index;                 // Индекс текущего цвета фона
    uint8_t __blink_mask;                           // Маска мигания цветом фона
    uint8_t __blink_enable;                         // Включено мигание цвета фона (0x00 - включено, 0xFF - выключено)
    uint8_t __scale_gradations_count;               // Количество основных градаций шкалы, которые с надписями числовых значений величины
    uint8_t __scale_sub_gradations_count;           // Количество маленьких градаций шкалы
    int16_t __tittle_offset_x;                      // Смещение заголовка по оси X

signals:
    // Начинается установка значения величины
    void signal_value_set(uint8_t degree, uint8_t selected_color_index, uint8_t selected_color_index_blink_mask);

public:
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
    explicit Indicator(QWidget * parent, QTimer * update_timer, QString tittle, int8_t treshold_underrange,
                       int8_t treshold_very_small, int8_t treshold_small, int8_t treshold_large, int8_t treshold_very_large,
                       int8_t treshold_overrange, uint16_t height = 180, uint8_t scale_gradations_count = 5, uint8_t scale_sub_gradations_count = 30, int16_t tittle_offset_x = 120);
    // Установка значения отображаемой величины
    void value_set(int8_t value);

private:
    // Масштабирование значений
    static int16_t scale(int16_t x, int16_t x1, int16_t x2, int16_t y1, int16_t y2);

protected:
    // Событие перерисовки визуального компонента
    void paintEvent(QPaintEvent * event) override;
    // Событие изменения размера визуального компонента
    void resizeEvent(QResizeEvent * event) override;

private slots:
    // Перерисовка цвета фона визуального компонента
    void paint_changed_backround(QPainter * painter);
    // Рисование неизменяемых частей визуального компонента
    void paint_static_parts(void);
    // Перерисовка поворота стрелки визуального компонента
    void paint_changed_parts(QPainter * painter);
    // Реакция на сигнал signal_value_set(), который инициируется методом value_set()
    void slot_value_set(uint8_t degree, uint8_t selected_color_index, uint8_t blink_enable);
    // Реакция на сигнал timeout() таймера __update_timer
    void slot_update_timer_timeout(void);
};
