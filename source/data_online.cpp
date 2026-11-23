#include "data_online.h"
#include <iostream>

Data_Online::Data_Online(Communication * communication, QObject * parent)
: QObject(parent)
{
    __data_update_timer = new QTimer(this);
    QObject::connect(communication, &Communication::response_ok, this, &Data_Online::data_update, Qt::QueuedConnection);
    QObject::connect(__data_update_timer, &QTimer::timeout, this, &Data_Online::cmd_online_data_get_send);
    QObject::connect(this, &Data_Online::cmd_send, communication, &Communication::request_build);
    __data_update_timer->start(500);
}

void Data_Online::cmd_online_data_get_send(void)
{
    emit cmd_send(COMMAND_ONLINE_DATA_GET, 0);
}

void Data_Online::data_update(uint8_t cmd, Data response_data)
{
    if(cmd == COMMAND_ONLINE_DATA_GET)
    {
        data = response_data;
        emit data_updated(data);
    }
}
