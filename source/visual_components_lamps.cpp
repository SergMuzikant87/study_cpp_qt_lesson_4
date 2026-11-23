////////////////////////////////////////////////////////////////////////////////////
/*
    Визуальные компоненты: "лампочка" и "много лампочек".
    разработал Николаев Сергей
*/
////////////////////////////////////////////////////////////////////////////////////

#include "visual_components_lamps.h"
#include <qt6/QtGui/QResizeEvent>
#include <qt6/QtCore/QRect>

//////////////////////////////////////////////////////////////////////////////////////////
/*
    Одна лампочка.
*/
/////////////////////////////////////////////////////////////////////////////////////////

// Размер визуального компонента
const unsigned int Status_Lamp::visual_component_width = 150;
const unsigned int Status_Lamp::visual_component_height = 150;
const unsigned int Status_Lamp::lamp_offset_top = 50;
const unsigned int Status_Lamp::lamp_offset_bottom = 10;
const unsigned int Status_Lamp::lamp_diametr = (visual_component_height - lamp_offset_top - lamp_offset_bottom);
const unsigned int Status_Lamp::lamp_offset_left = (visual_component_width - lamp_diametr) >> 1;

/*
    кэш рисунков лампочки с разными цветами закраски лампочки рисуются
    и сохраняются в кэш только 1 раз при создании 1-го экземпляра класса
    и этот 1 кэш далее используется для всех экземпляров класса
*/
QList<QPixmap> Status_Lamp::__drawing_lamps_cache {};
// варианты цветов закраски лампочки
QColor Status_Lamp::__backround_colors[LAMP_COLORS_COUNT] {};

// лампочки с разными цветами закраски нарисованы и сохранены в кэше
bool Status_Lamp::__is_cached = false;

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
Status_Lamp::Status_Lamp(QWidget * parent, QString tittle, QTimer * update_timer, uint8_t lamp_colors_set_mask, bool blink_enable)
: QWidget(parent)
{
    setFixedWidth(visual_component_width);
    setFixedHeight(visual_component_height);

    __tittle = tittle;
    __lamp_colors_set_mask = lamp_colors_set_mask;
    __blink_enable = blink_enable;
    __update_timer = update_timer;
    if(__update_timer == nullptr)
    {
        QObject::connect(this, &Status_Lamp::valaue_set_complite, this, &Status_Lamp::backround_color_update, Qt::QueuedConnection);
    }
    else
    {
        QObject::connect(__update_timer, &QTimer::timeout, this, &Status_Lamp::backround_color_update, Qt::QueuedConnection);
    }

    value_set(false);
}

// Установка запроса на включение/выключение лампочки
void Status_Lamp::value_set(bool value)
{
    __value = value;
    if(__update_timer == nullptr)
    {
        emit valaue_set_complite();
    }
}

// Событие перерисовки визуального компонента
void Status_Lamp::paintEvent(QPaintEvent * event)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    int offset_x = 0;
    int offset_y = 0;
    __lamp_enable = (__lamp_enable & __blink_enable & __value) ^ __value;
    uint8_t color_index = (__lamp_colors_set_mask >> (((uint8_t)__lamp_enable) << 1)) & 3;
    painter.drawPixmap(offset_x, offset_y, __drawing_lamps_cache[color_index]);
    painter.drawPixmap(offset_x, offset_y, __drawing_label_cache);
}

// Событие изменения размера визуального компонента
void Status_Lamp::resizeEvent(QResizeEvent * event)
{
    unsigned int tittle_offset_x = 5;
    unsigned int tittle_offset_y = 5;
    unsigned int tittle_width = visual_component_width - (tittle_offset_x << 1);
    unsigned int tittle_height = lamp_offset_top - (tittle_offset_y << 1);

    // Лампочки разных цветов
    // Рисуются 1 раз сразу для всех обьектов
    if(!__is_cached)
    {
        __is_cached = true;
        __backround_colors[LAMP_COLOR_GRAY_INDEX] = Qt::lightGray;
        __backround_colors[LAMP_COLOR_GREEN_INDEX] = Qt::green;
        __backround_colors[LAMP_COLOR_YELLOW_INDEX] = Qt::yellow;
        __backround_colors[LAMP_COLOR_RED_INDEX] = Qt::red;

        __drawing_lamps_cache.reserve(LAMP_COLORS_COUNT);
        for(uint8_t index = 0; index < LAMP_COLORS_COUNT; index++)
        {
            __drawing_lamps_cache.append(QPixmap(event->size()));
            __drawing_lamps_cache[index].fill(Qt::transparent);
            QPainter painter(&__drawing_lamps_cache[index]);
            painter.setRenderHint(QPainter::Antialiasing);
            painter.setPen(QPen(Qt::black, 3));
            painter.setBrush(__backround_colors[index]);
            painter.drawEllipse(lamp_offset_left, lamp_offset_top, lamp_diametr, lamp_diametr);
        }
    }

    // Рисуется 1 раз для каждого из обьектов
    __drawing_label_cache = QPixmap(event->size());
    __drawing_label_cache.fill(Qt::transparent);
    QPainter painter(&__drawing_label_cache);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setFont(QFont("Times New Roman", 12, QFont::Bold));
    QRect rect(tittle_offset_x, tittle_offset_y, tittle_width, tittle_height);
    painter.drawText(rect, Qt::AlignHCenter | Qt::AlignTop, __tittle);

    QWidget::resizeEvent(event);
}

// Запрос на перерисовку визуального компонента
void Status_Lamp::backround_color_update(void)
{
    update();
}

//////////////////////////////////////////////////////////////////////////////////////////
/*
    Много лампочек
*/
//////////////////////////////////////////////////////////////////////////////////////////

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
Status_Lamps::Status_Lamps(QWidget * parent, QString main_tittle, QList<QString> lamps_tittles, QTimer * update_timer, uint64_t lamps_colors_set_mask, uint16_t blink_enable_mask)
: QWidget(parent)
{
    const unsigned int lamps_count = lamps_tittles.size();
    const unsigned int visual_component_width = (Status_Lamp::visual_component_width + (Status_Lamp::visual_component_width >> 1)) * lamps_count;
    const unsigned int visual_component_height = (Status_Lamp::visual_component_height + (Status_Lamp::visual_component_height >> 1));
    resize(visual_component_width, visual_component_height);

    // Выделение памяти для основных визуальных компонентов
    QVBoxLayout * main_layout = new QVBoxLayout(this);
    QLabel * main_tittle_label = new QLabel(main_tittle, this);
    QWidget * lamps_widget = new QWidget(this);
    QHBoxLayout * lamps_layout = new QHBoxLayout(lamps_widget);

    // Стиль обводка
    const QString border_style =
    (
        "border: 2px solid #555555;"
        "border-radius: 8px;"
        "padding: 5px;"
    );

    // Стиль текста главного заголовка визуального компонента
    const QString main_tittle_style =
    (
        "font-family: 'Verdana'; "
        "font-size: 15px; "
        "color: #111111;"
    );

    // Установка свойств главного заголовка визуального компонента
    main_tittle_label->setMaximumHeight(50);
    main_tittle_label->setStyleSheet(main_tittle_style);
    lamps_widget->setStyleSheet(border_style);

    // Установка свойств слоя лампочек
    lamps_layout->setDirection(QHBoxLayout::RightToLeft);
    lamps_layout->setSpacing(0);
    lamps_layout->setContentsMargins(10, 10, 0, 0);

    // Установка свойств главного слоя
    main_layout->setSpacing(0);
    main_layout->setContentsMargins(0, 0, 0, 0);
    main_layout->addWidget(main_tittle_label, 0, Qt::AlignHCenter);
    main_layout->addWidget(lamps_widget);

    // Создание лампочек
    for(unsigned int index = 0; index < lamps_count; index++)
    {
        __lamps.append(new Status_Lamp(lamps_widget, lamps_tittles[index], update_timer, (lamps_colors_set_mask & 0xF), (blink_enable_mask & 0x1)));
        __lamps[index]->setStyleSheet(border_style);
        lamps_layout->addWidget(__lamps[index]);
        lamps_colors_set_mask >>= 4;
        blink_enable_mask >>= 1;
    }
}

// Установка команд на включение/выключения лампочек
// Каждой лампочке соответствует 1 разряд.
void Status_Lamps::values_mask_set(uint16_t values_mask)
{
    for(int index = 0; index < __lamps.size(); index++)
    {
        __lamps[index]->value_set(values_mask & 1);
        values_mask >>= 1;
    }
}

//////////////////////////////////////////////////////////////////////////////////////////
