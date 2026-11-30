#include "window_start.h"
#include "communication.h"
#include "functions.h"
#include <qt6/QtCore/QRect>

Window_Start::Window_Start(const Options * const options, Communication * communication, Data_Online * data_online, QWidget * parent)
: QWidget(parent),
__options(options),
__communication(communication),
__data_online(data_online)
{

    // Размер окна
    setMinimumWidth(__options->window_start_width);
    setMaximumWidth(__options->window_start_width);
    setMinimumHeight(__options->window_start_height);
    setMaximumHeight(__options->window_start_height);

    // Выделение памяти для всех визуальных компонентов
    main_layout = new QVBoxLayout(this);
    serial_port_group = new QGroupBox("Последовательный порт", this);
    serial_port_group_layout = new QVBoxLayout(serial_port_group);
    serial_port_select_combobox = new QComboBox(serial_port_group);
    serial_port_select_combobox->addItems(communication->available_ports_names_get());

    __visual_components_update_timer = new QTimer(this);
    cons_lamps = new Status_Lamps(this, __options->cons_main_tittle, __options->cons_tittles, __visual_components_update_timer, 0x0000000044444444, 0x0000);
    error_lamps = new Status_Lamps(this, __options->errors_main_tittle, __options->errors_tittles, __visual_components_update_timer, 0x00000000CCCCCCCC, 0x00FF);
    __visual_components_update_timer->start(__options->visual_components_update_interval_ms);

    control_group = new QGroupBox(this);
    control_group_layout = new QHBoxLayout(control_group);

    mode_select_group = new QGroupBox("Выбор режима работы", control_group);
    mode_select_group_layout = new QVBoxLayout(mode_select_group);
    mode_select_auto_radiobutton = new QRadioButton("автоматический", mode_select_group);
    mode_select_man_radiobutton = new QRadioButton("ручной", mode_select_group);

    pos_group = new QGroupBox("Позиция", control_group);
    pos_group_layout = new QVBoxLayout(pos_group);
    pos_set_label = new QLabel("Заданная позиция", pos_group);
    pos_set_progressbar = new QProgressBar(pos_group);
    pos_act_label = new QLabel("Текущая позиция", pos_group);
    pos_act_progressbar = new QProgressBar(pos_group);

    pos_buttons_group = new QGroupBox(pos_group);
    pos_buttons_group_layout = new QHBoxLayout(pos_buttons_group);
    pos_inc_button = new QPushButton("вправо", pos_buttons_group);
    pos_dec_button = new QPushButton("влево", pos_buttons_group);

    motor_group = new QGroupBox(control_group);
    motor_layout = new QHBoxLayout(motor_group);
    motor_status = new Status_Rotation(motor_group, "Двигатель", __visual_components_update_timer);

    temp_sensor_group = new QGroupBox(control_group);
    temp_sensor_group_layout = new QVBoxLayout(temp_sensor_group);
    temp_sensor_indicator = new Indicator(this, __visual_components_update_timer, "Температура", 15, 25, 45, 55, 85, 115);

    // Инициализация визуальных компонентов главного слоя
    main_layout->addWidget(serial_port_group);
    main_layout->addWidget(cons_lamps);
    main_layout->addWidget(error_lamps);
    main_layout->addWidget(control_group);

    // Инициализация визуальных компонентов последовательного порта
    serial_port_group_layout->addWidget(serial_port_select_combobox, 0, Qt::AlignLeft | Qt::AlignTop);
    serial_port_group->setLayout(serial_port_group_layout);
    serial_port_select_combobox->setPlaceholderText("Выбор последовательного порта:");
    serial_port_group->setFixedHeight(70);

    //Инициализация визуальных компонентов выбора режима работы
    mode_select_group_layout->addWidget(mode_select_auto_radiobutton);
    mode_select_group_layout->addWidget(mode_select_man_radiobutton);
    mode_select_group->setLayout(mode_select_group_layout);
    mode_select_man_radiobutton->setChecked(true);

    // Инициализация визуальных компонентов слоя элементов управления
    control_group_layout->addWidget(mode_select_group);
    control_group_layout->addWidget(motor_group);
    control_group_layout->addWidget(pos_group);
    control_group_layout->addWidget(temp_sensor_group);

    motor_layout->addWidget(motor_status);

    pos_group_layout->addWidget(pos_set_label);
    pos_group_layout->addWidget(pos_set_progressbar);
    pos_group_layout->addWidget(pos_act_label);
    pos_group_layout->addWidget(pos_act_progressbar);
    pos_group_layout->addWidget(pos_buttons_group);

    pos_buttons_group_layout->addWidget(pos_dec_button);
    pos_buttons_group_layout->addWidget(pos_inc_button);

    temp_sensor_group_layout->addWidget(temp_sensor_indicator, 0, Qt::AlignTop);

    pos_inc_button->setCheckable(true);
    pos_dec_button->setCheckable(true);
    pos_inc_button->setText(" увеличить ");
    pos_dec_button->setText(" уменьшить ");
    pos_set_progressbar->setMinimum(options->position_minimum);
    pos_set_progressbar->setMaximum(options->position_maximum);
    pos_act_progressbar->setMinimum(options->position_minimum);
    pos_act_progressbar->setMaximum(options->position_maximum);
    pos_set_progressbar->setValue(options->position_minimum);
    pos_act_progressbar->setValue(options->position_minimum);


    QObject::connect(pos_inc_button, &QPushButton::clicked, this, &Window_Start::slot_pos_inc_cmd_build, Qt::QueuedConnection);
    QObject::connect(pos_dec_button, &QPushButton::clicked, this, &Window_Start::slot_pos_dec_cmd_build, Qt::QueuedConnection);
    QObject::connect(this, &Window_Start::cmd_send, communication, &Communication::request_build, Qt::QueuedConnection);
    QObject::connect(__visual_components_update_timer, &QTimer::timeout, this, &Window_Start::visual_components_update, Qt::QueuedConnection);
    QObject::connect(data_online, &Data_Online::data_updated, this, &Window_Start::visual_components_set, Qt::QueuedConnection);

}

static const int16_t PROGRESS_BAR_PERCENT_MINIMUM = 0;
static const int16_t PROGRESS_BAR_PERCENT_MAXIMUM = 100;

void Window_Start::slot_pos_inc_cmd_build(void)
{
    uint8_t cmd = COMMAND_SET_POS_INC;
    uint8_t increment = scale_int16(10, PROGRESS_BAR_PERCENT_MINIMUM, PROGRESS_BAR_PERCENT_MAXIMUM, __options->position_minimum, __options->position_maximum);
    emit cmd_send(cmd, increment);
}

void Window_Start::slot_pos_dec_cmd_build(void)
{
    uint8_t cmd = COMMAND_SET_POS_DEC;
    uint8_t increment = scale_int16(10, PROGRESS_BAR_PERCENT_MINIMUM, PROGRESS_BAR_PERCENT_MAXIMUM, __options->position_minimum, __options->position_maximum);
    emit cmd_send(cmd, increment);
}

void Window_Start::visual_components_update(void)
{
    pos_set_progressbar->setValue(__data_online->data.pos_set);
    pos_act_progressbar->setValue(__data_online->data.pos_act);
    motor_status->value_set
    (
        (__data_online->data.motor_move_clockwise || __data_online->data.motor_move_counter_clockwise),
        (rotation_direction_t)__data_online->data.motor_move_counter_clockwise
    );
}

void Window_Start::visual_components_set(Data & data)
{
    temp_sensor_indicator->value_set(data.temperature);
    cons_lamps->values_mask_set(data.cons);
    error_lamps->values_mask_set(data.errors);
}
