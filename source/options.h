#pragma once

#include <qt6/QtCore/QList>
#include <qt6/QtCore/QString>
#include <cstdint>

struct Options
{
    ////////////////////////////////////////////////////////////////////

    uint8_t position_minimum = 0;
    uint8_t position_maximum = 120;

    ////////////////////////////////////////////////////////////////////

    unsigned int visual_components_update_interval_ms = 500;
    unsigned int online_data_update_interval_ms = 500;

    ////////////////////////////////////////////////////////////////////

    unsigned int window_start_width = 1250;
    unsigned int window_start_height = 800;

    ////////////////////////////////////////////////////////////////////

    QString cons_main_tittle = "Разрешения";
    QString errors_main_tittle = "Блокировки";

    QList<QString> cons_tittles =
    {
        "Разрешение 1",
        "Разрешение 2",
        "Разрешение 3",
        "Разрешение 4",
        "Разрешение 5",
        "Разрешение 6",
        "Разрешение 7",
        "Разрешение 8"
    };

    QList<QString> errors_tittles =
    {
        "Блокировка 1",
        "Блокировка 2",
        "Блокировка 3",
        "Блокировка 4",
        "Блокировка 5",
        "Блокировка 6",
        "Блокировка 7",
        "Блокировка 8"
    };

    ////////////////////////////////////////////////////////////////////

    Options(int argc, char * argv[]);

    ////////////////////////////////////////////////////////////////////
};
