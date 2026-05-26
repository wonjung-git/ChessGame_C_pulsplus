#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include "gamemanager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

    void drawBoard();
    void handleClick(int row, int col);

private slots:
    void on_start_Button_clicked();

private:
    Ui::MainWindow *ui;
    GameManager gamemanager;

    //보드 버튼들 저장하는 2차원 배열
    QPushButton* boardButtons[8][8];

    //클릭상태 저장하는 변수
    //0 = 첫 클릭(선택) / 1 = 2번째 클릭(이동)
    bool clicked=0;
};
#endif // MAINWINDOW_H
