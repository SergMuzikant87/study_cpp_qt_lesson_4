#include "communication.h"
#include <qt6/QtCore/QRandomGenerator>
#include <qt6/QtCore/QDebug>

static uint8_t check_summ_calc(uint8_t * buffer, uint8_t size);
static bool check_summ_is_OK(uint8_t * buffer, uint8_t size);

////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    Базовый класс выполнения команд и получения ответов
*/
///////////////////////////////////////////////////////////////////////////////////////////////////////

Communication::Communication(Options * options, QObject * parent) : QObject(parent)
{
    __options = options;

    QObject::connect(this, &Communication::request_build_complite, this, &Communication::request_send_start, Qt::QueuedConnection);
    QObject::connect(this, &Communication::one_response_read_complite, this, &Communication::response_check, Qt::QueuedConnection);
}

void Communication::request_build(uint8_t cmd, uint8_t parametr)
{
    if(cmd >= COMMANDS_COUNT)
    {
        return;
    }

    Request request;
    request.begin = REQUEST_BEGIN_BYTE;
    request.cmd = cmd;
    request.parametr = parametr;
    request.check_summ = check_summ_calc(request.bytes, (REQUEST_SIZE - 1));

    emit request_build_complite(request);
}

void Communication::request_send_start(Request request)
{

}

void Communication::response_bytes_read(void)
{

}

void Communication::response_check(Response response)
{
    if(!check_summ_is_OK((uint8_t *)&response, RESPONSE_SIZE))
    {
        return;
    }

    if(response.begin != RESPONSE_BEGIN_BYTE)
    {
        return;
    }

    if(response.cmd >= COMMANDS_COUNT)
    {
        return;
    }

    if(response.status != STATUS_COMPLITE)
    {
        return;
    }

    emit response_ok(response.cmd, response.data);
}

QList<QString> Communication::available_ports_names_get()
{
    return QList<QString> {};
}

////////////////////////////////////////////////////////////////////////////////////////////
/*
    Класс выполнения команд и получения ответов по последовательному порту
*/
////////////////////////////////////////////////////////////////////////////////////////////

Communication_Serial_Port::Communication_Serial_Port(Options * options, QObject * parent)
: Communication(options, parent)
{

}

void Communication_Serial_Port::request_send_start(Request request)
{

}

void Communication_Serial_Port::response_bytes_read(void)
{

}

QList<QString> Communication_Serial_Port::available_ports_names_get()
{
    return QList<QString> {};
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
    Класс симмуляции выполнения команд и получения ответов
*/
/////////////////////////////////////////////////////////////////////////////////////////////////////////

Communication_Simulation::Communication_Simulation(Options * options, QObject * parent)
: Communication(options, parent)
{
    uint8_t * cur_data_byte_pointer = ((uint8_t *)(&data));
    uint8_t data_size = sizeof(data);
    while(data_size--)
    {
        *cur_data_byte_pointer++ = 0;
    }

    data_update_timer = new QTimer(this);
    QObject::connect(data_update_timer, &QTimer::timeout, this, &Communication_Simulation::data_update, Qt::QueuedConnection);
    data_update_timer->start(500);
}

QList<QString> Communication_Simulation::available_ports_names_get(void)
{
    return QList<QString>
    {
        "Симмуляция последовательного порта 1",
        "Симмуляция последовательного порта 2",
        "Симмуляция последовательного порта 3"
    };
}

void Communication_Simulation::request_send_start(Request request)
{
    if(request.begin != REQUEST_BEGIN_BYTE)
    {
        return;
    }

    if(!check_summ_is_OK(request.bytes, sizeof(request)))
    {
        return;
    }

    Response response;
    response.begin = RESPONSE_BEGIN_BYTE;
    response.cmd = request.cmd;
    response.parametr = request.parametr;
    response.status = STATUS_COMPLITE;
    for(uint8_t index = 0; index < RESPONSE_DATA_SIZE; index++)
    {
        *(((uint8_t *)&response.data) + index) = 0;
    }

    if(request.cmd == COMMAND_SET_POS_INC)
    {
        data.pos_set += request.parametr;
        if(data.pos_set > __options->position_maximum)
        {
            data.pos_set = __options->position_minimum;
        }
    }
    else if(request.cmd == COMMAND_SET_POS_DEC)
    {
        data.pos_set -= request.parametr;
        if(data.pos_set > __options->position_maximum)
        {
            data.pos_set = __options->position_maximum;
        }
    }
    else if(request.cmd == COMMAND_ONLINE_DATA_GET)
    {
        response.data = data;
    }
    else
    {
        response.status = STATUS_UNKNOWN_COMMAND;
    }

    response.check_summ = check_summ_calc((uint8_t *)&response, RESPONSE_SIZE - 1);

    emit one_response_read_complite(response);
}

void Communication_Simulation::response_bytes_read()
{

}

void Communication_Simulation::data_update(void)
{

    data.motor_move_clockwise = (data.pos_act < data.pos_set);
    data.motor_move_counter_clockwise = (data.pos_act > data.pos_set);
    data.pos_act += data.motor_move_clockwise;
    data.pos_act -= data.motor_move_counter_clockwise;

    data.temperature
    =
    data_temperature_simulate.update
    (
        static_cast<float>((__options->position_maximum - __options->position_minimum) >> 1),
        static_cast<float>(data.pos_act),
        0.75,
        0.0099,
        0.89,
        2
    );

    if(!(data_random_update_counter & 0x03))
    {
        data.cons = QRandomGenerator::global()->bounded(0x00, 0xFF);
        data.errors = QRandomGenerator::global()->bounded(0x00, 0xFF);
        data.mode = QRandomGenerator::global()->bounded(0, 1);
    }
    data_random_update_counter = (data_random_update_counter + 1) & 0x0F;
}

////////////////////////////////////////////////////////////////////////////////////////////
/*
    Вспомогательные функции
*/
////////////////////////////////////////////////////////////////////////////////////////////

static uint8_t check_summ_calc(uint8_t * buffer, uint8_t size)
{
    uint8_t cc = 0;
    while(size--)
    {
        cc += *buffer++;
    }
    return ~cc;
}

static bool check_summ_is_OK(uint8_t * buffer, uint8_t size)
{
    return check_summ_calc(buffer, size) == 0;
}

///////////////////////////////////////////////////////////////////////////////////////////
