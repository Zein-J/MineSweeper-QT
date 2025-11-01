/*
 * Author: Zein Al Jaradat
 * Date: Feb 13, 2025
 *
 * mainwindow.h
 *
 * Image Resources by: Goose Ninja
 * Link: https://gooseninja.itch.io/pixel-minesweeper
 */
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGridLayout>
#include <QPushButton>
#include <ctime>

#include <gametile.h>
#include <popwindow.h>

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

    static const int WIDTH = 30;
    static const int HEIGHT = 16;
    static const int BOMBS = 99;
    static const int WIN = ((WIDTH*HEIGHT)-BOMBS);

    QGridLayout * getGridLayout();
    void initializeGame(int start_x, int start_y);
    void resetToEmpty();

    ~MainWindow();

private:
    void initializeGrid();
    void reveal(GameTile *tile);

    int revealed;
    bool start, running;
    GameTile *buttonList[WIDTH][HEIGHT];
    QGridLayout *grid;
    PopWindow *p;

private slots:
    void onLeftClicked();
    void onRightClicked();
};
#endif // MAINWINDOW_H
