#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    try{
        QApplication a(argc, argv);
        MainWindow w;
        w.show();
        return QApplication::exec();
    }
    catch(const std::exception& e){
        qDebug() << e.what();
        return 1;
    }
    catch(...){
        qDebug() << "main() 오류";
        return 1;
    }
}
