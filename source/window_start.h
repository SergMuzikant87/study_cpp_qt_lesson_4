#pragma once

#include "options.h"
#include "data_online.h"
#include "communication.h"
#include "visual_components_lamps.h"
#include "visual_component_indicator.h"
#include "visual_component_rotation.h"
#include <qt6/QtWidgets/qwidget.h>
#include <qt6/QtWidgets/QVBoxLayout>
#include <qt6/QtWidgets/QHBoxLayout>
#include <qt6/QtWidgets/QGroupBox>
#include <qt6/QtWidgets/QRadioButton>
#include <qt6/QtWidgets/QLabel>
#include <qt6/QtWidgets/QComboBox>
#include <qt6/QtWidgets/QProgressBar>
#include <qt6/QtWidgets/QSlider>
#include <qt6/QtWidgets/QPushButton>
#include <qt6/QtCore/QTimer>

class Window_Start : public QWidget
{
    Q_OBJECT

signals:
    void cmd_send(uint8_t cmd, uint8_t parametr);

public:
    explicit Window_Start(const Options * const options, Communication * communication, Data_Online * data_online, QWidget * parent = nullptr);

private:
    const Options * const __options = nullptr;
    Communication * __communication = nullptr;
    Data_Online * __data_online = nullptr;

    QVBoxLayout * main_layout = nullptr;
    QVBoxLayout * mode_select_group_layout = nullptr;

    Status_Lamps * cons_lamps = nullptr;
    Status_Lamps * error_lamps = nullptr;
    QTimer * __visual_components_update_timer = nullptr;

    QGroupBox * control_group = nullptr;
    QHBoxLayout * control_group_layout = nullptr;

    QGroupBox * mode_select_group = nullptr;
    QRadioButton * mode_select_auto_radiobutton = nullptr;
    QRadioButton * mode_select_man_radiobutton = nullptr;

    QGroupBox * serial_port_group = nullptr;
    QVBoxLayout * serial_port_group_layout = nullptr;
    QComboBox * serial_port_select_combobox = nullptr;

    QGroupBox * pos_group = nullptr;
    QVBoxLayout * pos_group_layout = nullptr;
    QLabel * pos_set_label = nullptr;
    QProgressBar * pos_set_progressbar = nullptr;
    QLabel * pos_act_label = nullptr;
    QProgressBar * pos_act_progressbar = nullptr;
    QGroupBox * pos_buttons_group = nullptr;
    QHBoxLayout * pos_buttons_group_layout = nullptr;
    QPushButton * pos_inc_button = nullptr;
    QPushButton * pos_dec_button = nullptr;

    QGroupBox * motor_group = nullptr;
    QHBoxLayout * motor_layout = nullptr;
    Status_Rotation * motor_status = nullptr;

    QGroupBox * temp_sensor_group = nullptr;
    QVBoxLayout * temp_sensor_group_layout = nullptr;
    Indicator * temp_sensor_indicator = nullptr;

private slots:
    void slot_pos_inc_cmd_build(void);
    void slot_pos_dec_cmd_build(void);
    void visual_components_update(void);
    void visual_components_set(Data & data);
};
