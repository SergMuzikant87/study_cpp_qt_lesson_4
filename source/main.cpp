#include "options.h"
#include "communication.h"
#include "data_online.h"
#include "window_start.h"
#include <qt6/QtWidgets/qapplication.h>

int main(int argc, char * argv[])
{
    QApplication app(argc, argv);
    Options options(argc, argv);
    Communication_Simulation communication_simulation(&options);
    Data_Online data_online(&communication_simulation);
    Window_Start * window_start = new Window_Start(&options, &communication_simulation, &data_online);
    window_start->show();
    return app.exec();
}
