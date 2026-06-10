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
    void check_dot(int row, int col);
    void clear_dot();

private slots:
    void on_start_Button_clicked();

    void on_ResetButton_clicked();

private:
    Ui::MainWindow *ui;
    GameManager gamemanager;

    //보드 버튼들 저장하는 2차원 배열
    QPushButton* boardButtons[8][8];

    //클릭상태 저장하는 변수들(handleClick에서 사용)
    //0 = 첫 클릭(선택) / 1 = 2번째 클릭(이동)
    bool clicked=0;

    //이동가능한 칸을 저장하는 변수
    std::vector<std::vector<int>> validate_board;

    Piece *select_piece;

    int b_time = 60, w_time=60;

    void updateStatus();

    //timer부분
    void onTick();
    QTimer* m_timer;
    void timeOut(bool color);

};
#endif // MAINWINDOW_H
