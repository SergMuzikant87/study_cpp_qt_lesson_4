#pragma once

#include "options.h"
#include "data_struct.h"
#include "functions.h"
#include <cstdint>
#include <qt6/QtCore/QObject>
#include <qt6/QtCore/QTimer>

// Значение первого байта запроса
#define REQUEST_BEGIN_BYTE 0x80
// Нормальное значение первого байта ответа
#define RESPONSE_BEGIN_BYTE REQUEST_BEGIN_BYTE

// Размер одного запроса
#define REQUEST_SIZE 4
// Размер данных одного ответа
#define RESPONSE_DATA_SIZE (sizeof(Data))
// Размер одного ответа
#define RESPONSE_SIZE (RESPONSE_DATA_SIZE + 5)

// Список команд запросов
typedef enum : uint8_t
{
    COMMAND_NOP,
    COMMAND_SET_POS_INC,
    COMMAND_SET_POS_DEC,
    COMMAND_ONLINE_DATA_GET,
    COMMANDS_COUNT
}commands_t;

// Статусы ответа
typedef enum : uint8_t
{
    STATUS_COMPLITE,
    STATUS_NOT_COMPLITE,
    STATUS_UNKNOWN_COMMAND
}status_t;

// Структура запроса
typedef union
{
    struct
    {
        uint8_t begin;
        uint8_t cmd;
        uint8_t parametr;
        uint8_t check_summ;
    };
    uint8_t bytes[REQUEST_SIZE];
}Request;

// Структура ответа
typedef union
{
    struct
    {
        uint8_t begin;
        uint8_t cmd;
        uint8_t parametr;
        uint8_t status;
        Data data;
        uint8_t check_summ;
    };
    uint8_t bytes[RESPONSE_SIZE];
}Response;

// Базовый класс выполнения команд и получения ответов
class Communication : public QObject
{
    Q_OBJECT

protected:
    Options * __options = nullptr;

signals:
    void request_build_complite(Request request);
    void one_response_read_complite(Response response);
    void response_ok(uint8_t cmd, Data response_data);

public:
    Communication(Options * options = nullptr, QObject * parent = nullptr);
    virtual QList<QString> available_ports_names_get(void);
    void request_build(uint8_t cmd, uint8_t parametr);

protected slots:
    virtual void request_send_start(Request request);
    virtual void response_bytes_read(void);
    void response_check(Response response);
};

// Класс выполнения команд и получения ответов по последовательному порту
class Communication_Serial_Port : public Communication
{
    Q_OBJECT

    uint8_t response_byte_index;

public:
    Communication_Serial_Port(Options * options = nullptr, QObject * parent = nullptr);
    virtual QList<QString> available_ports_names_get(void) override;

protected slots:
    virtual void request_send_start(Request request) override;
    virtual void response_bytes_read(void) override;

};

/////////////////////////////////////////////////////////////////////////////////////

// Класс симмуляции выполнения команд и получения ответов
class Communication_Simulation : public Communication
{
    Q_OBJECT

    QTimer * data_update_timer = nullptr;
    Data data;
    PID_Regulyator data_temperature_simulate;
    uint8_t data_random_update_counter;

public:
    Communication_Simulation(Options * options = nullptr, QObject * parent = nullptr);
    QList<QString> available_ports_names_get(void) override;

protected slots:
    virtual void request_send_start(Request request) override;
    virtual void response_bytes_read(void) override;
    void data_update(void);
};

//////////////////////////////////////////////////////////////////////////////////////

