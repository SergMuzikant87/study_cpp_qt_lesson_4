#pragma once

#include "data_struct.h"
#include "communication.h"
#include <cstdint>
#include <qt6/QtCore/QObject>
#include <qt6/QtCore/QTimer>

class Data_Online : public QObject
{
    Q_OBJECT

    QTimer * __data_update_timer = nullptr;

signals:
    void cmd_send(uint8_t cmd, uint8_t parametr);
    void data_updated(Data & data);

public:
    Data_Online(Communication * communication, QObject * parent = nullptr);

public slots:
    void cmd_online_data_get_send(void);
    void data_update(uint8_t cmd, Data response_data);

public:
    Data data;
};
