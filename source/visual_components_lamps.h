////////////////////////////////////////////////////////////////////////////////////
/*
    Визуальные компоненты: "лампочка" и "много лампочек".
    разработал Николаев Сергей
*/
////////////////////////////////////////////////////////////////////////////////////

#pragma once
#include "options.h"
#include <cstdint>
#include <qt6/QtCore/qstring.h>
#include <qt6/QtCore/QTimer>
#include <qt6/QtGui/QPainter>
#include <qt6/QtGui/QColor>
#include <qt6/QtWidgets/qwidget.h>
#include <qt6/QtWidgets/QLabel>
#include <qt6/QtWidgets/QVBoxLayout>
#include <qt6/QtWidgets/QGroupBox>
#include <qt6/QtCore/QObject>
#include <qt6/QtCore/QDebug>
#include <qt6/QtCore/QList>

/////////////////////////////////////////////////////////////////////////////////////////
/*
    Класс визуального компонента "лампочка".
*/
/////////////////////////////////////////////////////////////////////////////////////////

// Есть 2 массива: массив возможных цветов закраски лампочки и массив Pixmap нарисованных
// лампочек с соответствующими цветами закраски. Соответственно, это перечисление нужно
// чтобы удобно было взаимодействовать с этими массивами.
typedef enum : uint8_t
{
    LAMP_COLOR_GRAY_INDEX,
    LAMP_COLOR_GREEN_INDEX,
    LAMP_COLOR_YELLOW_INDEX,
    LAMP_COLOR_RED_INDEX,
    LAMP_COLORS_COUNT
}lamp_backround_colors_t;

// Установка маски цветов закраски лампочки
// lamp_enable_color_index - индекс цвета закраски лампочки, когда лампочка включена
// lamp_disable_color_index - индекс цвета закраски лампочки, когда лампочка выключена
//2 разряда есть на выбор одного цвета и 2 разряда на выбор другого итого один символ в 16-ричной системе счисления
#define LAMP_COLORS_SET_MASK(lamp_enable_color_index, lamp_disable_color_index)\
((((((uint8_t)lamp_enable_color_index) << 2) | ((uint8_t)lamp_disable_color_index))) & 0xF)

// Класс визуального компонента "лампочка"
class Status_Lamp : public QWidget
{
    Q_OBJECT

    /*
        кэш рисунков лампочки с разными цветами закраски лампочки рисуются
        и сохраняются в кэш только 1 раз при создании 1-го экземпляра класса
        и этот 1 кэш далее используется для всех экземпляров класса
    */
    static QList<QPixmap> __drawing_lamps_cache;
    // варианты цветов закраски лампочки
    static QColor __backround_colors[LAMP_COLORS_COUNT];
    // лампочки с разными цветами закраски нарисованы и сохранены в кэше
    static bool __is_cached;
    // кэш рисунка заголовка визуального компонента, для каждого экземпляра класса свой.
    QPixmap __drawing_label_cache;
    // таймер по сигналу timeout которого происходит перерисовка визуального компонента
    QTimer * __update_timer;
    // заголовок визуального компонента
    QString __tittle;
    // Маска цветов закраски лампочки
    // Разряды 0 и 1 - индекс цвета выключенной лампочки
    // Разряды 2 и 3 - индекс увета включенной лампочки
    union
    {
        uint8_t __lamp_colors_set_mask;
        struct
        {
            uint8_t __lamp_disable_color_index : 2;
            uint8_t __lamp_enable_color_index : 2;
            uint8_t __empty : 6;
        };
    };
    // Внешний запрос на включение лампочки
    bool __value;
    // Включение мигания лампочки
    bool __blink_enable;

protected:
    // Команда на включение лампочки с учётом мигания
    bool __lamp_enable;

public:
    // Размер визуального компонента
    static const unsigned int visual_component_width;
    static const unsigned int visual_component_height;
    static const unsigned int lamp_offset_top;
    static const unsigned int lamp_offset_bottom;
    static const unsigned int lamp_diametr;
    static const unsigned int lamp_offset_left;

public:
    /*
        Конструктор визуального компонента "лампочка"
        Параметры:
            QWidget * parent
            QString tittle - заголовок визуального компонента, который отображается
                над лампочкой значение по умолчанию "Лампочка".
            QTimer * update_timer - таймер, по сигналу "timeout" которого
                происходит перерисовка визуального компонента. Если значение этого
                указателя равно nullptr, то перерисовка происходит не по таймеру, а сразу
                после установки нового значения команды включения/выключения лампочки.
            lamp_colors_set_mask - маска цветов закраски лампочки. Разряды 0 и 1 - индекс
                цвета выключенной лампочки. Разряды 2 и 3 - индекс увета включенной лампочки.
                То есть на выбор цветов 2-х состояний "выключено" и "включено" 1 символ
                16-чной системы счисления. Значение по умолчанию 0x04. Что соотеветствует
                индексам: 0 (серый) - для цвета состояния "выключено" и 1 (зелёный) - для
                цвета состояния "включено".
            bool blink_enable - включение мигания лампочки при состоянии "включено".
                По умолчанию лампочка не мигает.
    */
    Status_Lamp(QWidget * parent = nullptr, QString tittle = "Лампочка", QTimer * update_timer = nullptr,
    uint8_t lamp_colors_set_mask = LAMP_COLORS_SET_MASK(LAMP_COLOR_GREEN_INDEX, LAMP_COLOR_GRAY_INDEX),
    bool blink_enable = false);

protected:
    // Событие перерисовки визуального компонента
    void paintEvent(QPaintEvent * event) override;
    // Событие изменения размера визуального компонента
    void resizeEvent(QResizeEvent * event) override;

signals:
    // Установка нового запроса (включение/выключение) лампочки завершено
    void valaue_set_complite(void);

public slots:
    // Установка нового запроса на включение/выключение лампочки
    void value_set(bool value);

private slots:
    // Запрос на перерисовку визуального компонента
    void backround_color_update(void);
};

///////////////////////////////////////////////////////////////////////////////////////////
/*
    Много лампочек
*/
///////////////////////////////////////////////////////////////////////////////////////////

class Status_Lamps : public QWidget
{
    Q_OBJECT

    // Лампочки
    QList<Status_Lamp *> __lamps;

public:
    /*
        Конструктор визуального компонента "много лампочек"
        Параметры:
            QWidget * parent
            QString main_tittle - главный заголовок визуального компонента, который
                отображается сверху посередине.
            QList<QString> lamps_tittles - заголовок для каждой лампочки. Количество лампочек
                визуального компонента вычисляется по количеству элементов этого списка.
            QTimer * update_timer - таймер, по сигналу "timeout" которого
                происходит перерисовка визуального компонента. Если значение этого
                указателя равно nullptr, то перерисовка происходит не по таймеру, а сразу
                после установки нового значения команды включения/выключения лампочек.
            uint64_t lamps_colors_set_mask - маска цветов закраски лампочек. На каждую лампочку
                по одному символу в 16-чной системе счисления, то есть по 4 разряда, соответственно,
                на выбор каждого цвета каждой лампочки по 2 разряда. Допустим нужно выбрать цвета
                отображения статусов "лампочки 0". Соответственно на их выбор первые 4 разряда.
                Разряды 0 и 1 - индекс цвета выключенной "лампочки 0". Разряды 2 и 3 - индекс цвета
                включенной "лампочки 0". Значение по умолчанию 0x4444444444444444, что соответствует
                для всех лампочек индексам: 0 (серый) - для цвета состояния "выключено"
                и индексу 1 (зелёный) - для цвета состояния "включено".
            bool blink_enable_mask - маска включение мигания лампочек при состоянии "включено".
                Каждой лампочке соответствует 1 разряд. По умолчанию лампочка 0x0000 (для всех
                лампочек мигание выключено).
    */
    Status_Lamps(QWidget * parent = nullptr, QString main_tittle = "Много лампочек", QList<QString> lamps_tittles = {}, QTimer * update_timer = nullptr,
    uint64_t lamps_colors_set_mask = 0x4444444444444444, uint16_t blink_enable_mask = 0x0000);

    // Установка команд на включение/выключения лампочек
    // Каждой лампочке соответствует 1 разряд.
    void values_mask_set(uint16_t values_mask);
};

///////////////////////////////////////////////////////////////////////////////////////
